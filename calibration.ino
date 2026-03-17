float Rmean = 0;
float Gmean = 0;
float Bmean = 0;

int R;
int G;
int B;

void calibrate(){
  int c = 0;
  for (int i = 0; i < 50; i++){
    analogWrite(A0, 1024);
    analogWrite(A1, 0);
    analogWrite(A2, 0);
    delay(25);
    R = analogRead(A3);
    analogWrite(A0, 0);
    analogWrite(A1, 0);
    analogWrite(A2, 0);
    delay(25);
    analogWrite(A0, 0);
    analogWrite(A1, 1024);
    analogWrite(A2, 0);
    delay(25);
    G = analogRead(A3);
    analogWrite(A0, 0);
    analogWrite(A1, 0);
    analogWrite(A2, 0);
    delay(25);
    analogWrite(A0, 0);
    analogWrite(A1, 0);
    analogWrite(A2, 1024);
    delay(25);
    B = analogRead(A3);
    analogWrite(A0, 0);
    analogWrite(A1, 0);
    analogWrite(A2, 0);
    delay(25);

    Rmean += R;
    Gmean += G;
    Bmean += B;
    c++;
    Serial.println(c);
  }
  Rmean = Rmean / c * 1.0;
  Gmean = Gmean / c * 1.0;
  Bmean = Bmean / c * 1.0; 
}

void setup() {
  pinMode(A0, OUTPUT);
  pinMode(A1, OUTPUT);
  pinMode(A2, OUTPUT);
  pinMode(A3, INPUT);
  Serial.begin(115200);
  calibrate();
}

void loop() {
  Serial.print("Rmean = "); Serial.print(Rmean); Serial.print("\nGmean = "); Serial.print(Gmean); Serial.print("\nBmean = "); Serial.println(Bmean);
  delay(100000);
}
