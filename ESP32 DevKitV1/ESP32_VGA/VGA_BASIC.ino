#include <ESP32Lib.h>
#include <Ressources/CodePage437_8x8.h>

// Create the VGA Device instance
VGA3Bit vga;

void setup() {
  // Initialize at your stable 400x300 resolution with your working pins
  vga.init(vga.MODE400x300, GPIO_NUM_23, GPIO_NUM_22, GPIO_NUM_21, GPIO_NUM_18, GPIO_NUM_19);
  
  // Clear the screen to a deep black background
  vga.clear(vga.RGB(0, 0, 0));
  
  // Select the standard font style for text rendering
  vga.setFont(CodePage437_8x8);

  // ==========================================
  // 1. TOP HEADER LINES
  // ==========================================
  // Line 1: White system header text
  vga.setTextColor(vga.RGB(255, 255, 255));
  vga.setCursor(20, 15);
  vga.print("ESP32 HARDWARE BASELINE ONLINE");

  // Line 2: Cyan resolution confirmation text
  vga.setTextColor(vga.RGB(0, 255, 255));
  vga.setCursor(20, 30);
  vga.print("Resolution Locked: 400x300");

  // ==========================================
  // 2. LARGE STRUCTURAL WHITE FRAME BORDER
  // ==========================================
  // Draws an empty box across the whole workspace
  // rect(startX, startY, width, height, color)
  vga.rect(15, 55, 365, 225, vga.RGB(255, 255, 255));

  // ==========================================
  // 3. LARGE BLUE SHAPE
  // ==========================================
  // Draw the bright solid Blue square block on the left side
  // fillRect(startX, startY, width, height, color)
  vga.fillRect(40, 85, 80, 80, vga.RGB(0, 0, 255));

  // ==========================================
  // 4. COLOR SPECTRUM GRID TITLE
  // ==========================================
  vga.setTextColor(vga.RGB(255, 255, 255));
  vga.setCursor(150, 85);
  vga.print("8-Color Spectrum Grid:");

  // ==========================================
  // 5. COLOR SPECIFICATION LIST
  // ==========================================
  // Arrays defining the 8 physical colors and their respective index indicators
  int colors[] = {
    vga.RGB(0, 0, 0),       // 0: Black
    vga.RGB(255, 0, 0),     // 1: Red
    vga.RGB(0, 255, 0),     // 2: Green
    vga.RGB(0, 0, 255),     // 3: Blue
    vga.RGB(255, 255, 0),   // 4: Yellow
    vga.RGB(0, 255, 255),   // 5: Cyan
    vga.RGB(255, 0, 255),   // 6: Magenta
    vga.RGB(255, 255, 255)  // 7: White
  };

  int startY = 105; // Initial baseline height for the list rows
  int spacing = 20; // Exact distance spacing between each color row

  for (int i = 0; i < 8; i++) {
    int currentY = startY + (i * spacing);

    // Draw the tiny filled colored block label indicator
    vga.fillRect(150, currentY, 40, 14, colors[i]);
    
    // Draw an outline around the small block so black remains visible to learners
    vga.rect(150, currentY, 40, 14, vga.RGB(255, 255, 255));

    // Print text row variables matching the hardware mapping matrix
    vga.setTextColor(vga.RGB(255, 255, 255));
    vga.setCursor(200, currentY + 3); // Slightly shifted down to align vertically with blocks
    vga.print("Color Index Pin State: ");
    vga.print(i);
  }
}

void loop() {
  // Static code framework execution loop
}
