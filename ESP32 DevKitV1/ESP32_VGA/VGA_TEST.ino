#include <ESP32Lib.h>
#include <Ressources/CodePage437_8x8.h> 

// Create the VGA Device instance
VGA3Bit vga;

// Variables to simulate live tracking data
float cpuTemp = 44.2;
long lastUpdate = 0;

// Hardcoded Version 1 (21x21) QR Code matrix for the text: "ESP32-VGA"
// 1 = Black module, 0 = White module
const byte qrWidth = 21;
const byte qrMatrix[21][21] = {
  {1,1,1,1,1,1,1,0,0,1,1,0,1,0,1,1,1,1,1,1,1},
  {1,0,0,0,0,0,1,0,1,0,1,0,0,0,1,0,0,0,0,0,1},
  {1,0,1,1,1,0,1,0,1,0,0,1,1,0,1,0,1,1,1,0,1},
  {1,0,1,1,1,0,1,0,0,0,1,1,0,0,1,0,1,1,1,0,1},
  {1,0,1,1,1,0,1,0,1,1,0,0,0,0,1,0,1,1,1,0,1},
  {1,0,0,0,0,0,1,0,0,0,1,0,1,0,1,0,0,0,0,0,1},
  {1,1,1,1,1,1,1,0,1,0,1,0,1,0,1,1,1,1,1,1,1},
  {0,0,0,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,0,0,0},
  {1,1,1,0,1,0,0,0,1,0,0,0,0,1,0,1,1,0,1,1,0},
  {1,0,0,1,0,1,1,1,0,0,1,0,1,1,0,0,0,1,0,0,0},
  {0,0,1,0,1,0,0,0,0,1,0,1,0,0,1,0,0,1,1,1,1},
  {0,1,0,1,0,0,0,0,0,0,1,1,1,0,0,1,1,0,1,0,0},
  {1,1,0,0,1,1,0,1,0,1,0,1,0,0,1,0,0,0,0,1,1},
  {0,0,0,0,0,0,0,0,0,0,1,0,0,1,0,1,0,1,1,0,0},
  {1,1,1,1,1,1,1,0,1,1,0,0,1,1,1,0,1,1,0,1,0},
  {1,0,0,0,0,0,1,0,1,1,0,1,1,1,0,1,0,0,0,1,0},
  {1,0,1,1,1,0,1,0,0,1,1,1,0,0,0,0,0,1,0,1,0},
  {1,0,1,1,1,0,1,0,1,0,1,0,0,1,0,1,1,1,1,0,0},
  {1,0,1,1,1,0,1,0,0,0,0,1,1,0,1,0,0,1,0,0,1},
  {1,0,0,0,0,0,1,0,1,1,0,1,0,0,0,1,1,0,0,1,0},
  {1,1,1,1,1,1,1,0,0,1,1,1,0,0,1,0,0,0,1,1,1}
};

// Function to draw the QR code on screen
void drawQRCode(int startX, int startY, int pixelScale) {
  // 1. Draw a white background frame (with padding/quiet zone)
  int totalSize = qrWidth * pixelScale;
  vga.fillRect(startX - 4, startY - 4, totalSize + 8, totalSize + 8, vga.RGB(255, 255, 255));

  // 2. Loop through the matrix and draw the black squares
  for (int y = 0; y < qrWidth; y++) {
    for (int x = 0; x < qrWidth; x++) {
      if (qrMatrix[y][x] == 1) {
        vga.fillRect(startX + (x * pixelScale), startY + (y * pixelScale), pixelScale, pixelScale, vga.RGB(0, 0, 0));
      }
    }
  }
}

void setup() {
  // Initialize at your stable 400x300 resolution
  vga.init(vga.MODE400x300, GPIO_NUM_23, GPIO_NUM_22, GPIO_NUM_21, GPIO_NUM_18, GPIO_NUM_19);
  vga.clear(vga.RGB(0, 0, 0)); 
  vga.setFont(CodePage437_8x8);

  // --- TOP STATUS BAR ---
  vga.setTextColor(vga.RGB(0, 255, 255)); 
  vga.setCursor(8, 8);
  vga.print("MAIN MONITOR SYSTEM v1.0");
  
  vga.setTextColor(vga.RGB(255, 255, 255));
  vga.setCursor(312, 8); 
  vga.print("GRID: 50x37");

  // Sleek dividing line underneath the header
  vga.line(8, 20, 392, 20, vga.RGB(255, 255, 255));

  // --- STATIC LABELS ---
  int startY = 32;
  int rowGap = 14; 

  // Column 1 Labels
  vga.setTextColor(vga.RGB(0, 255, 0)); 
  vga.setCursor(8, startY + (0 * rowGap)); vga.print("CPU_TEMP :");
  vga.setCursor(8, startY + (1 * rowGap)); vga.print("RAM_FREE :");
  vga.setCursor(8, startY + (2 * rowGap)); vga.print("STORAGE  :");
  vga.setCursor(8, startY + (3 * rowGap)); vga.print("UPTIME   :");

  // Column 1 Static Values
  vga.setTextColor(vga.RGB(255, 255, 255)); 
  vga.setCursor(96, startY + (1 * rowGap)); vga.print("192 KB");
  vga.setCursor(96, startY + (2 * rowGap)); vga.print("OK [SPIFFS]");

  // Column 2 Labels
  vga.setTextColor(vga.RGB(255, 255, 0)); 
  vga.setCursor(208, startY + (0 * rowGap)); vga.print("NET_STATE:");
  vga.setCursor(208, startY + (1 * rowGap)); vga.print("IP_ADDR  :");
  vga.setCursor(208, startY + (2 * rowGap)); vga.print("WIFI_CH  :");
  vga.setCursor(208, startY + (3 * rowGap)); vga.print("PING_MS  :");

  // Column 2 Static Values
  vga.setTextColor(vga.RGB(255, 255, 255)); 
  vga.setCursor(296, startY + (0 * rowGap)); vga.print("CONNECTED");
  vga.setCursor(296, startY + (1 * rowGap)); vga.print("192.168.1.9");
  vga.setCursor(296, startY + (2 * rowGap)); vga.print("CH 6");
  vga.setCursor(296, startY + (3 * rowGap)); vga.print("14 ms");

  // --- LOWER PANEL: NOTIFICATIONS / MESSAGE LOG ---
  vga.line(8, 105, 392, 105, vga.RGB(255, 255, 255)); 
  
  vga.setTextColor(vga.RGB(255, 0, 255)); 
  vga.setCursor(8, 115);
  vga.print(">> Live Log Stream initialized.");
  
  vga.setTextColor(vga.RGB(255, 255, 255));
  vga.setCursor(8, 129);
  vga.print(">> MQTT Broker connection established.");
  vga.setCursor(8, 143);
  vga.print(">> System online. Scan QR to connect.");

  // --- DRAW THE QR CODE ---
  // Positions the QR code at X=310, Y=115 with a block scaling size of 3x3 pixels
  drawQRCode(310, 115, 3);
}

void loop() {
 
}
