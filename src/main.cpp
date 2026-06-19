#include <Arduino.h>
#if defined(ARDUINO_ARCH_RP2040) || defined(USBCON)
#include <Mouse.h>
#endif

// Configuration
const unsigned long MOVE_INTERVAL_MS = 2000; // ジグル間隔
const int MOVE_PIXELS = 3; // 1回あたりの移動ピクセル数

// simple x,y position delta choices: up, down, left, right
const int DELTAS[4][2] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};

unsigned long lastMove = 0;

void setup() {
	// シリアルはデバッグ用
	Serial.begin(115200);
	while (!Serial && millis() < 2000) {}
	Serial.println("MouseJiggler starting...");

#if defined(ARDUINO_ARCH_RP2040) || defined(USBCON)
		// Mouse HID を有効化
		delay(10);
		Mouse.begin();
#else
	Serial.println("Warning: Mouse HID may not be available on this board.");
#endif

	// 起動と同時に即ジグル1回
	lastMove = millis() - MOVE_INTERVAL_MS;
}

void doJiggleOnce() {
#if defined(ARDUINO_ARCH_RP2040) || defined(USBCON)
	// choose random direction among 4
	int idx = random(0, 4);
	int dx = DELTAS[idx][0] * MOVE_PIXELS;
	int dy = DELTAS[idx][1] * MOVE_PIXELS;
	Serial.print("Jiggling dx="); Serial.print(dx);
	Serial.print(" dy="); Serial.println(dy);
	Mouse.move(dx, dy, 0);
#else
	Serial.println("doJiggleOnce: Mouse.move skipped (no HID)");
#endif
}

void loop() {
	unsigned long now = millis();
	if (now - lastMove >= MOVE_INTERVAL_MS) {
		lastMove = now;
		doJiggleOnce();
	}
	// 軽いスリープでループを小休止
	delay(10);
}