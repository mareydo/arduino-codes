#define IN_PIN 7
#define OUT_PIN 8
void setup() 
{
  Serial.begin(9600);
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(IN_PIN, INPUT_PULLUP);
  digitalWrite(LED_BUILTIN, LOW);
  pinMode(OUT_PIN, INPUT_PULLUP);

  Serial.println("Sniffer start");
  Serial.print("IN pin: ");
  Serial.println(digitalRead(IN_PIN));
}

void loop() 
{
  Serial.println(digitalRead(IN_PIN));
}
