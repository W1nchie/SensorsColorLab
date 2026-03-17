
int R = 0;
int G = 0;
int B = 0;

float Rmean = 0;
float Gmean = 0;
float Bmean = 0;

void calibrate(){
  uint32_t t = millis() / 1000ul;
  int c = 0;
  while (t - (millis() / 1000ul) < 1);
    digitalWrite(A0, HIGH);
    digitalWrite(A1, LOW);
    digitalWrite(A2, LOW);
    delay(25);
    R = analogRead(A3);
    delay(25);
    digitalWrite(A0, LOW);
    digitalWrite(A1, HIGH);
    digitalWrite(A2, LOW);
    delay(25);
    G = analogRead(A3);
    delay(25);
    digitalWrite(A0, LOW);
    digitalWrite(A1, LOW);
    digitalWrite(A2, HIGH);
    delay(25);
    B = analogRead(A3);
    delay(25);

    Rmean += R;
    Gmean += G;
    Bmean += B;
    c++;

  Rmean = Rmean / c * 1.0;
  Gmean = Gmean / c * 1.0;
  Bmean = Bmean / c * 1.0; 
}

float Rlow = 102.94;
float Glow = 135.48;
float Blow = 131.60;

float Rhigh = 571.06;
float Ghigh = 602.02;
float Bhigh = 528.18;

void setup() {
  pinMode(A0, OUTPUT);
  pinMode(A1, OUTPUT);
  pinMode(A2, OUTPUT);
  pinMode(A3, INPUT);
  Serial.begin(115200);
}

void readColor(int* color){
  analogWrite(A0, 512);
  analogWrite(A1, 0);
  analogWrite(A2, 0);
  delay(25);
  R = analogRead(A3);
  analogWrite(A0, 0);
  analogWrite(A1, 0);
  analogWrite(A2, 0);
  delay(25);
  analogWrite(A0, 0);
  analogWrite(A1, 512);
  analogWrite(A2, 0);
  delay(25);
  G = analogRead(A3);
  analogWrite(A0, 0);
  analogWrite(A1, 0);
  analogWrite(A2, 0);
  delay(25);
  analogWrite(A0, 0);
  analogWrite(A1, 0);
  analogWrite(A2, 512);
  delay(25);
  B = analogRead(A3);
  analogWrite(A0, 0);
  analogWrite(A1, 0);
  analogWrite(A2, 0);
  delay(25);
  R = min(255, max(0, map(R, Rlow, Rhigh, 0, 255)));
  G = min(255, max(0, map(G, Glow, Ghigh, 0, 255)));
  B = min(255, max(0, map(B, Blow, Bhigh, 0, 255)));
  (color[0]) = R;
  (color[1]) = G;
  (color[2]) = B;
}

int Rt = 195;
int Gt = 139;
int Bt = 110;

void detectColor(int* color){
  if (color[0] >= Rt){
    Serial.println("RED");
  } else if (color[1] >= Gt){
    Serial.println("GREEN");
  } else if (color[2] >= Bt){
    Serial.println("BLUE");
  } else {
    Serial.println("UNKNOWN");
  }
}

void rgb2hsv(int* color){
  float Max = max(color[0], max(color[1], color[2]));
  float Min = min(color[0], min(color[1], color[2]));
  float H = 0;
  if (Max == color[0]){
    H = 60 * (color[1] - color[2])/(Max - Min);
    if (color[1] < color[2]){
      H += 360;
    }
  } else if (Max == color[1]){
    H = 60 * (color[2] - color[0])/(Max - Min) + 120;
  } else {
    H = 60 * (color[0] - color[1])/(Max - Min) + 240;
  }
  float S = 0;
  if (Max != 0){
    S = 100*(1 - (1.0*Min)/(1.0*Max));
  }
  float V = Max;
  color[0] = H;
  color[1] = S;
  color[2] = V;
}

void detectHSV(int* color){
  int H = color[0];
  int S = color[1];
  if (H <= 10 || H >= 350){
    if (S >= 90){
      Serial.println("RED");
    } else if (70 <= S && S <= 85){
      Serial.println("ORANGE");
    } else {
      Serial.println("UNKNOWN");
    }
  } else if (35 <= H && H <= 50){
    Serial.println("YELLOW");
  } else if (140 <= H && H <= 160){
    Serial.println("GREEN");
  } else if (215 <= H && H <= 230){
    Serial.println("BLUE");
  } else if (310 <= H && H <= 330){
    Serial.println("PURPLE");
  } else {
    Serial.println("UNKNOWN");
  }
}

void loop() {
  int color[3] = {0, 0, 0};
  readColor(color);
  detectColor(color);
  rgb2hsv(color);
  detectHSV(color);
}
