#include <WiFi.h>
#include <WebServer.h>
#include <WiFiManager.h>  // Install via Arduino Library Manager
#include <ESP32Lib.h>
#include <Ressources/CodePage437_8x8.h> // Crisp 8x8 font

// Initialize VGA Object
VGA3Bit vga;

// Web Server operating on standard HTTP Port 80
WebServer server(80);

// Shared Global Variables for dynamic dashboard updates
String webMessage = "Waiting for web transmission...";
int totalWebRequests = 0;
String ipAddressStr = "0.0.0.0";
unsigned long lastMetricsUpdate = 0;

// Function to serve the HTML webpage dashboard hosted by the ESP32
void handleRoot() {
  totalWebRequests++;
  
  // If the user submits text via the webpage form
  if (server.hasArg("message")) {
    webMessage = server.arg("message");
    if (webMessage.length() > 25) {
      webMessage = webMessage.substring(0, 25); // Enforce grid constraints
    }
  }

  // Pure Semantic HTML Webpage Code
  String html = "<!DOCTYPE html><html><head><meta name='viewport' content='width=device-width, initial-scale=1'>";
  html += "<style>body{font-family:sans-serif; background:#121212; color:#fff; text-align:center; padding:20px;}";
  html += "input[type=text]{padding:10px; width:80%; max-width:300px; border-radius:4px; border:1px solid #444; background:#222; color:#fff;}";
  html += "input[type=submit]{padding:10px 20px; background:#00d2ff; border:none; border-radius:4px; color:#000; font-weight:bold; cursor:pointer; margin-left:5px;}";
  html += ".card{background:#1e1e1e; padding:25px; border-radius:8px; display:inline-block; box-shadow:0 4px 10px rgba(0,0,0,0.5);}</style></head>";
  html += "<body><h2>🤖 ESP32 VGA Monitor Control</h2>";
  html += "<div class='card'><h3>Update Monitor Body Text</h3>";
  html += "<form action='/' method='POST'>";
  html += "<input type='text' name='message' placeholder='Type something...' maxlength='25' required>";
  html += "<input type='submit' value='Send to VGA'>";
  html += "</form><p>Current Message on Screen: <strong>" + webMessage + "</strong></p>";
  html += "<p>Total Hits: " + String(totalWebRequests) + "</p></div></body></html>";

  server.send(200, "text/html", html);
}

// Helper function to build clean ASCII single-line geometric layouts on screen
void drawBoxFrame(int x1, int y1, int x2, int y2, uint32_t color) {
  vga.setTextColor(color);
  
  // Corners (Single line variants)
  vga.setCursor(x1, y1); vga.print((char)218); // ┌
  vga.setCursor(x2, y1); vga.print((char)191); // ┐
  vga.setCursor(x1, y2); vga.print((char)192); // └
  vga.setCursor(x2, y2); vga.print((char)217); // ┘
  
  // Horizontal borders (─)
  for (int x = x1 + 8; x < x2; x += 8) {
    vga.setCursor(x, y1); vga.print((char)196); 
    vga.setCursor(x, y2); vga.print((char)196); 
  }
  // Vertical borders (│)
  for (int y = y1 + 8; y < y2; y += 8) {
    vga.setCursor(x1, y); vga.print((char)179); 
    vga.setCursor(x2, y); vga.print((char)179); 
  }
}

void setup() {
  Serial.begin(115200);

  // 1. Fire up the VGA pipeline first so you can monitor the status visually
  vga.init(vga.MODE400x300, GPIO_NUM_23, GPIO_NUM_22, GPIO_NUM_21, GPIO_NUM_18, GPIO_NUM_19);
  vga.clear(vga.RGB(0, 0, 0));
  vga.setFont(CodePage437_8x8);

  vga.setTextColor(vga.RGB(255, 255, 0));
  vga.setCursor(20, 40);
  vga.print("STATUS: Starting WiFi Portal...");
  vga.setCursor(20, 60);
  vga.print("Connect phone to Access Point: 'ESP32_VGA_PORTAL'");

  // 2. Initialize WiFiManager (Captive Portal configuration helper)
  WiFiManager wm;
  // If it can't connect to saved networks, it starts an Access Point named "ESP32_VGA_PORTAL"
  if (!wm.autoConnect("ESP32_VGA_PORTAL")) {
    vga.clear(vga.RGB(255, 0, 0));
    vga.setCursor(20, 40);
    vga.print("Failed to connect. Restarting...");
    delay(3000);
    ESP.restart();
  }

  // 3. Clear setup text once connected successfully
  vga.clear(vga.RGB(0, 0, 0));
  ipAddressStr = WiFi.localIP().toString();

  // 4. Hook up the web server routes
  server.on("/", HTTP_GET, handleRoot);
  server.on("/", HTTP_POST, handleRoot);
  server.begin();

  // 5. Draw the static structural HTML frameset elements using single ASCII lines
  drawBoxFrame(0, 0, 392, 24, vga.RGB(255, 255, 255));      // Header border Box
  drawBoxFrame(0, 24, 160, 240, vga.RGB(255, 255, 255));    // Sidebar box
  drawBoxFrame(160, 24, 392, 240, vga.RGB(255, 255, 255));  // Main body box
  drawBoxFrame(0, 240, 392, 288, vga.RGB(255, 255, 255));   // Footer box

  // Intersecting structural cross-connect nodes (Single-line joints)
  vga.setTextColor(vga.RGB(255, 255, 255));
  vga.setCursor(0, 24); vga.print((char)195);   // ├
  vga.setCursor(160, 24); vga.print((char)194); // ┬
  vga.setCursor(392, 24); vga.print((char)180); // ┤
  vga.setCursor(0, 240); vga.print((char)195);  // ├
  vga.setCursor(160, 240); vga.print((char)193); // ┴
  vga.setCursor(392, 240); vga.print((char)180); // ┤

  // --- POPULATE STATIC COMPONENT STRINGS ---
  // Header text content
  vga.setTextColor(vga.RGB(0, 255, 255)); // Cyan
  vga.setCursor(8, 8); vga.print("ESP32 SEMANTIC DASHBOARD");

  // Sidebar navigation panel items
  vga.setTextColor(vga.RGB(255, 255, 0)); // Yellow text elements
  vga.setCursor(8, 40);  vga.print("NAVIGATION");
  vga.line(8, 50, 152, 50, vga.RGB(100, 100, 100)); // Internal border line divider
  vga.setTextColor(vga.RGB(255, 255, 255));
  vga.setCursor(8, 64);  vga.print("> Overview");
  vga.setCursor(8, 80);  vga.print("> Sys Metrics");
  vga.setCursor(8, 96);  vga.print("> Control Pan");
  vga.setCursor(8, 112); vga.print("> Web Inputs");

  // Main Body Panel initial static descriptors
  vga.setTextColor(vga.RGB(0, 255, 0)); // Green panel tags
  vga.setCursor(172, 40); vga.print("MAIN VIEWPORT SECTION");
  vga.setTextColor(vga.RGB(150, 150, 150));
  vga.setCursor(172, 64); vga.print("Server Status : Running");
  vga.setCursor(172, 80); vga.print("Web Hits Count: ");
  vga.setCursor(172, 112); vga.print("User Live Web Input:");

  // Footer context identifiers
  vga.setTextColor(vga.RGB(0, 255, 255));
  vga.setCursor(8, 252); vga.print("Footer System Engine Active");
}

void loop() {
  // Listen constantly for incoming client request packets over HTTP
  server.handleClient();

  // Refresh dynamic dashboard variable sections smoothly every 500ms
  if (millis() - lastMetricsUpdate > 500) {
    lastMetricsUpdate = millis();

    // 1. Handle IP address assignment tracking inside header block (.c_str() fixed)
    vga.fillRect(256, 8, 128, 8, vga.RGB(0, 0, 0));
    vga.setTextColor(vga.RGB(255, 255, 255));
    vga.setCursor(256, 8);
    vga.print("IP: "); 
    vga.print(ipAddressStr.c_str());

    // 2. Handle dynamic server hits counter updating metrics block
    vga.fillRect(296, 80, 48, 8, vga.RGB(0, 0, 0));
    vga.setTextColor(vga.RGB(255, 255, 255));
    vga.setCursor(296, 80); vga.print(totalWebRequests);

    // 3. Clear and draw live user message string dynamically updated from the web form (.c_str() fixed)
    vga.fillRect(172, 128, 208, 8, vga.RGB(0, 0, 0));
    vga.setTextColor(vga.RGB(0, 255, 255)); // Bright Cyan highlights for messages
    vga.setCursor(172, 128); 
    vga.print(webMessage.c_str());

    // 4. Update the running clock readout dynamically inside footer block
    vga.fillRect(280, 252, 96, 8, vga.RGB(0, 0, 0));
    vga.setTextColor(vga.RGB(255, 255, 255));
    vga.setCursor(280, 252);
    vga.print("Uptime: "); vga.print(millis() / 1000); vga.print("s");
  }
}
