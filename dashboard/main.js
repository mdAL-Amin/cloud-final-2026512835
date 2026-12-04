
const { app, BrowserWindow } = require("electron");
const path = require("path");

function createWindow() {
  const win = new BrowserWindow({
    width: 1200,
    height: 800,
    minWidth: 800,
    minHeight: 600,

    webPreferences: {
      nodeIntegration: false,
      contextIsolation: true
    }
  });

  // Load the SenseCloud dashboard
  win.loadFile(path.join(__dirname, "dashboard.html"));

  // Optional: Open Developer Tools for debugging
  // win.webContents.openDevTools();
}

// Create the main application window
app.whenReady().then(() => {
  createWindow();

  // macOS: Reopen a window when the dock icon is clicked
  app.on("activate", () => {
    if (BrowserWindow.getAllWindows().length === 0) {
      createWindow();
    }
  });
});

// Quit when all windows are closed (except on macOS)
app.on("window-all-closed", () => {
  if (process.platform !== "darwin") {
    app.quit();
  }
});
