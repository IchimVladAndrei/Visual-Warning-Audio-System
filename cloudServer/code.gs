function doGet(e) {
  var sheet = SpreadsheetApp.getActiveSpreadsheet().getActiveSheet();
  var status = e.parameter.status;
  var duration = e.parameter.duration;
  var timestamp = e.parameter.timestamp;

  sheet.appendRow([timestamp, status, duration]);
  return ContentService.createTextOutput("Logged successfully");
}
