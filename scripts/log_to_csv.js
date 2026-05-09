const fs = require("fs");
const path = require("path");
const ExcelJS = require("exceljs");
const readline = require("readline");
const { SerialPort } = require("serialport");
const { ReadlineParser } = require("@serialport/parser-readline");

function parseArgs() {
  const args = process.argv.slice(2);
  const out = {
    port: null,
    baud: 9600,
    out: "logs/attendance.xlsx",
    stdin: false,
  };

  for (let i = 0; i < args.length; i++) {
    if (args[i] === "--port") {
      out.port = args[i + 1];
      i++;
    } else if (args[i] === "--baud") {
      out.baud = Number(args[i + 1]);
      i++;
    } else if (args[i] === "--out") {
      out.out = args[i + 1];
      i++;
    } else if (args[i] === "--stdin") {
      out.stdin = true;
    }
  }

  if (!out.stdin && !out.port) {
    throw new Error("Missing --port (example: COM4)");
  }

  return out;
}

function ensureDir(filePath) {
  const dir = path.dirname(filePath);
  if (!fs.existsSync(dir)) {
    fs.mkdirSync(dir, { recursive: true });
  }
}

async function openWorkbook(filePath) {
  const fileExists = fs.existsSync(filePath);
  const workbook = new ExcelJS.Workbook();

  if (fileExists) {
    await workbook.xlsx.readFile(filePath);
  }

  let worksheet = workbook.getWorksheet("attendance");
  if (!worksheet) {
    worksheet = workbook.addWorksheet("attendance");
  }

  if (worksheet.rowCount > 0) {
    const firstRow = worksheet.getRow(1).values;
    const firstCell = String(firstRow[1] || "").trim();
    if (firstCell !== "Serial Number") {
      worksheet.spliceRows(1, worksheet.rowCount);
    }
  }

  return { workbook, worksheet };
}

async function main() {
  const args = parseArgs();
  ensureDir(args.out);

  const { workbook, worksheet } = await openWorkbook(args.out);
  let headerWritten = worksheet.rowCount > 0;
  let writeQueue = Promise.resolve();

  await workbook.xlsx.writeFile(args.out);
  if (args.stdin) {
    console.log("Reading from STDIN...");
  } else {
    console.log(`Listening on ${args.port} at ${args.baud} baud`);
  }
  console.log(`Writing to ${args.out}`);

  const enqueueWrite = () => {
    writeQueue = writeQueue
      .then(() => workbook.xlsx.writeFile(args.out))
      .then(() => console.log(`Wrote ${worksheet.rowCount} rows to ${args.out}`))
      .catch((err) => console.error("Write error:", err.message));
  };

  const isHeaderLine = (line) => {
    return line.startsWith("Serial Number,RFID Card Number");
  };

  const isDataLine = (line) => {
    const fields = line.split(",");
    if (fields.length < 7) return false;
    return /^\d+$/.test(fields[0].trim());
  };

  const handleLine = (line) => {
    const trimmed = line.toString().trim();
    if (!trimmed) return;

    if (!headerWritten) {
      if (!isHeaderLine(trimmed)) {
        console.log(`Skipped non-data line: ${trimmed}`);
        return;
      }

      const fields = trimmed.split(",");
      worksheet.addRow(fields);
      headerWritten = true;
      console.log(`Header added (${fields.length} columns)`);
      enqueueWrite();
      return;
    }

    if (isHeaderLine(trimmed)) {
      return;
    }

    if (!isDataLine(trimmed)) {
      console.log(`Skipped non-data line: ${trimmed}`);
      return;
    }

    const fields = trimmed.split(",");

    worksheet.addRow(fields);
    console.log(`Row added (${fields.length} columns)`);
    enqueueWrite();
    process.stdout.write(trimmed + "\n");
  };

  if (args.stdin) {
    const rl = readline.createInterface({ input: process.stdin, crlfDelay: Infinity });
    rl.on("line", handleLine);
    return;
  }

  const port = new SerialPort({ path: args.port, baudRate: args.baud });
  const parser = port.pipe(new ReadlineParser({ delimiter: "\n" }));
  parser.on("data", handleLine);

  port.on("error", (err) => {
    console.error("Serial error:", err.message);
    process.exit(1);
  });
}

main().catch((err) => {
  console.error("Startup error:", err.message);
  process.exit(1);
});
