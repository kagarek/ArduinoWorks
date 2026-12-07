int led_R = 7;
int led_Y = 4;
int led_G = 2;

void setup() {
  // put your setup code here, to run once:
pinMode(led_R, OUTPUT);
pinMode(led_Y, OUTPUT);
pinMode(led_G, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  // initial state - RED ON
  digitalWrite(led_R, HIGH);
  digitalWrite(led_Y, LOW);
  digitalWrite(led_G, LOW);
  delay(10000);

  // switch to green - red+yellow
  digitalWrite(led_Y, HIGH);
  delay(1000);

  // switch to green - red+yellow off, green on
  digitalWrite(led_R, LOW);
  digitalWrite(led_Y, LOW);
  digitalWrite(led_G, HIGH);
  delay(7000);

  // switch to red - green blinking
  int i=0;
  while (i<5) {
    digitalWrite(led_G, LOW);
    delay(500);
    digitalWrite(led_G, HIGH);
    delay(500);
    i=i+1;
  }

  // switch to red - green off, yellow on
  digitalWrite(led_G, LOW);
  digitalWrite(led_Y, HIGH);
  delay(2000);
  
}