#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Define OLED screen resolution
#define LENGTH(a) (sizeof(a)/sizeof(*(a)))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

#define WIDTH 128
#define HEIGHT 64

Adafruit_SSD1306 display(WIDTH, HEIGHT, &Wire, -1);

struct {
	int x;
	int dx;
	int width;
} bird;

int tick;

struct hurdle {
	int y;
	int thickness;
	int offset;
	int len;
	int dy;
};

struct {
	int len;
	struct hurdle data[1];
} hurdles;

float distance(int x1, int y1, int x2, int y2) {
	int dx = x2 - x1;
	int dy = y2 - y1;
	return sqrt(dx*dx + dy*dy);
}

void setup() {
	tick = 0;

	bird.x = WIDTH/2;
	bird.width = HEIGHT/4;

	memset(&hurdles, 0, sizeof(hurdles));

	Serial.begin(9600);

	pinMode(2, INPUT_PULLUP);
	pinMode(3, INPUT_PULLUP);
	pinMode(4, INPUT_PULLUP);

	display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
	display.clearDisplay();
	display.display();

	hurdles.data[hurdles.len].y = HEIGHT;
	hurdles.data[hurdles.len].dy = -2;
	hurdles.data[hurdles.len].thickness = 10;
	hurdles.data[hurdles.len].offset = 20;
	hurdles.data[hurdles.len].len = 50;


}

void loop() {
	int i, j;
	char buf[1024];

	display.clearDisplay();

	/* draw */
	display.fillRect(bird.x, 0, bird.width, bird.width, WHITE);

	for (i = 0; i < LENGTH(hurdles.data); i++) {
		struct hurdle *h = &hurdles.data[i];
		if (h->y <= 0) {
			continue;
		}

		display.fillRect(0, h->y, h->offset, h->thickness, WHITE);
		display.fillRect(h->offset+h->len, h->y, WIDTH-(h->offset+h->len), h->thickness, WHITE);
	}

	display.display();


	/* handle input */
	if (digitalRead(2) == LOW) {
		bird.dx += 5;
	}

	if (digitalRead(3) == LOW) {
		bird.dx += 5;
	}

	if (digitalRead(4) == LOW) {
		// no-op
	}

	/* collision detection */
	for (i = 0; i < LENGTH(hurdles.data); i++) {
		struct hurdle *h = &hurdles.data[i];
		if (h->y <= 0) {
			continue;
		}
		if (h->y > HEIGHT/4) {
			continue;
		}

		if (bird.x < h->offset) {
			exit(0);
		}

		if (bird.x+bird.width > h->offset+h->len) {
			exit(0);
		}
	}

	/* calculate */
	bird.x += bird.dx;
	bird.dx -= 1;

	for (i = 0; i < LENGTH(hurdles.data); i++) {
		struct hurdle *h = &hurdles.data[i];
		if (h->y <= 0) {
			h->y = HEIGHT;
			h->dy = -3;
			h->thickness = 10;
			h->offset = random(WIDTH);
			h->len = random(40, 100);
			continue;
		}
		h->y += h->dy;
	}

	if (bird.x <= 0) {
		exit(0);
	}

	if (bird.x >= WIDTH-bird.width-1) {
		bird.x = WIDTH-bird.width-1;
		bird.dx = -1;
	}

	delay(20);
	tick++;
}
