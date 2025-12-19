const fs = require("fs");
const { SerialPort } = require("serialport");
const { ReadlineParser } = require("@serialport/parser-readline");
const axios = require("axios");

const GOOGLE_SHEET_WEBHOOK =
  "https://script.google.com/macros/s/AKfycbxAWXTPgbBILu6p7r521QfCMp48zMvYXQhBs7vPFsHddhHdqi0GvLj_RjVPO-i0_wPk/exec";

/**
 * @function uploadRow
 * Uploads a row of data to a Google Sheets webhook.
 *
 * @param {string} timestamp - The timestamp of the event to be uploaded
 * @param {string} status - The status of the sound notification (OK/WARNING/DANGER)
 * @param {number} duration - The duration of the event in milliseconds
 */
function uploadRow(timestamp, status, duration) {
  const params = new URLSearchParams({
    timestamp,
    status,
    duration,
  });

  axios
    .get(`${GOOGLE_SHEET_WEBHOOK}?${params.toString()}`)
    .then((res) => console.log(" Uploaded to Google Sheets"))
    .catch((err) => console.error(" Upload failed:", err));
}

/**
 * @function connectAndWrite
 *
 * @throws {Error} If an unexpected error occurs during execution.
 *
 * @description
 * - Opens the selected port and listens for data parser
 * - Logs valid data lines to a CSV file (log.csv) with the format: `timestamp,status,duration`
 * - Uploads each valid row calling uploadRow()
 */
async function connectAndWrite() {
  console.log(" available ports are");
  try {
    const ports = await SerialPort.list();

    if (ports.length === 0) {
      console.log("No serial ports found.");
      return;
    }

    const selectedPort = ports.find((p) => p.path.includes("COM3"));

    if (!selectedPort) {
      console.log("COM3 not found.");
      return;
    }

    console.log("Connecting to", selectedPort.path);

    const port = new SerialPort({
      path: selectedPort.path,
      baudRate: 9600,
    });

    const parser = port.pipe(new ReadlineParser({ delimiter: "\n" }));

    const logFile = "log.csv";
    if (!fs.existsSync(logFile)) {
      fs.writeFileSync(logFile, "timestamp,status,duration\n");
    }

    parser.on("data", (line) => {
      const [timestamp, status, duration] = line.trim().split(",");

      if (timestamp && status && duration) {
        const now = new Date().toLocaleString("en-GB");
        const logLine = `${now},${status},${duration}\n`;
        fs.appendFileSync(logFile, logLine);
        console.log("Logged:", logLine.trim());
        uploadRow(now, status, duration);
      } else {
        console.log("Invalid line:", logLine.trim());
      }
    });

    port.on("open", () => {
      console.log("port opened");
    });

    port.on("error", (err) => {
      console.error("port error:", err.message);
    });
  } catch (err) {
    console.error("error:", err);
  }
}

connectAndWrite();
