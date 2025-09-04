int trigPin1 = 2;
int echoPin1 = 4;

int trigPin2 = 7;
int echoPin2 = 8;

int p1 = 3;
int p3 = 5;


int in1 = 10;
int in2 = 9;
int in3 = 12;
int in4 = 13;


long duration1;
long distance1;

long duration2;
long distance2;

int limitAway = 55;
int limitFollow = 45;
int limitBackwards = 10;

//get the range of the distance to action
int getRange(long distance) {
  if (distance > limitAway) {
    return 3; //after45cm
  } else if (distance > limitFollow && distance <= limitAway) {
    return 2; //between 45 and 30cm
  } else if (distance >= limitBackwards && distance <= limitFollow) {
    return 1; //between 30 and 15cm
  } else {
    return 0; // less than 15cm
  }
}

void ledAlt(){
analogWrite(A5, 0);
analogWrite(A3, 130);
delay(500);
analogWrite(A5, 130);
analogWrite(A3, 0);
}

void turnLeft(){
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
  Serial.println("left");
}

void turnRight(){
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
  Serial.println("right");
}

void goFront(){
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
    Serial.println("front");
}

void goBack(){
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
    Serial.println("back");
}

void stop(){
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
  Serial.println("stop");
}

void setup() {
  pinMode(trigPin1, OUTPUT);
  pinMode(echoPin1, INPUT);
  pinMode(trigPin2, OUTPUT);
  pinMode(echoPin2, INPUT);

  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

  pinMode (p1, OUTPUT);
  pinMode (p3, OUTPUT);

  Serial.begin(9600);
}


void loop() {
  digitalWrite(p1, HIGH);
  digitalWrite(p3, HIGH);


  digitalWrite (trigPin1, HIGH);
  delayMicroseconds (10) ;
  digitalWrite (trigPin1, LOW);
  duration1 = pulseIn (echoPin1, HIGH);
  distance1 = duration1 * 0.034 / 2;



  digitalWrite (trigPin2, HIGH);
  delayMicroseconds (10) ;
  digitalWrite (trigPin2, LOW);
  duration2 = pulseIn (echoPin2, HIGH);
  distance2 = duration2 * 0.034 / 2;


  int rangeLeft = getRange(distance1);
  int rangeRight = getRange(distance2);


Serial.println(distance1);
Serial.println(distance2);


if(rangeRight > rangeLeft){
  turnLeft();
}

else if(rangeRight < rangeLeft){
  turnRight();
}

else if(rangeRight == rangeLeft){
  //robot stops if dont sense something in the range
  if (rangeRight == 3){
    stop();
  }
  //robot go forward if something is far away
  else if (rangeRight == 2){
    goFront();
  }
  //robot stop if something is close to it
  else if (rangeRight == 1){
    stop();
  }
  //robot go bak if something is too close to it
  else if (rangeRight == 0){
    goBack();
  }
  }

ledAlt();
delay(200);


}
