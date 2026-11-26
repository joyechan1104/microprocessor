#define sw1 0
#define sw2 1
#define sw3 2
#define R 3
#define G 4
#define B 5

unsigned int cnt = 0;
unsigned int nowNum = 0;
char tsw1, tsw2;

void RGB_alloff();
void FND_alloff();
void TSW_alloff();
void ALL_off(); // RGB, FAN, TSW모두다 꺼버리기
void decord(int num);
void checkKeyIn(char *psw1, char *psw2);
void fastBlink(int num, int ms, int mode);
void down99();
void up99();
void over();
void reset();

void setup() 
{
  pinMode(0, INPUT); // sw1 풀업저항 안누르면1 누르면0
  pinMode(1, INPUT); // sw2
  pinMode(2, INPUT); // sw3
  pinMode(3, OUTPUT); // R
  pinMode(4, OUTPUT); // G
  pinMode(5, OUTPUT); // B
  pinMode(6, OUTPUT); // 2^0
  pinMode(7, OUTPUT); // 2^1
  pinMode(8, OUTPUT); // 2^2
  pinMode(9, OUTPUT); // 2^3
  pinMode(10, OUTPUT); // 좌측세그먼트
  pinMode(11, OUTPUT); // 우측세그먼트
  reset();
}

void loop()
{
  fastBlink(nowNum, 10, 0); // 현재숫자를 10ms마다 뿌리기
  ++cnt;
  if((cnt%2) == 0) // 20ms마다 실행
  {
    checkKeyIn(&tsw1, &tsw2);
    if(tsw1 == 1)
      down99();
    else if(tsw2 == 1)
      up99();
    else if(digitalRead(sw3) == 0)
      reset();
  }
}

void RGB_alloff()
{
  digitalWrite(3, 0);
  digitalWrite(4, 0);
  digitalWrite(5, 0);
}

void FND_alloff()
{
  digitalWrite(10, 0);
  digitalWrite(11, 0);
}

void TSW_alloff()
{
  tsw1 = 0;
  tsw2 = 0;
}

void ALL_off()
{
  RGB_alloff();
  FND_alloff();
  TSW_alloff();
}

void decord(int num)
{
  digitalWrite(6, (num>>0) & 1);
  digitalWrite(7, (num>>1) & 1);
  digitalWrite(8, (num>>2) & 1);
  digitalWrite(9, (num>>3) & 1);
}

void checkKeyIn(char *psw1, char *psw2)
{
  static unsigned char swRead1, swRead2;
  if(digitalRead(sw1) == 0) // 버튼을 누른 상태면
  {
    ++swRead1;
    if(swRead1 == 50) // 20ms마다 실행되므로 50이되면 1000ms 1초가 된다.
    {
      *psw1 = 1; // *psw1이 가리키는 tsw1이 1이된다.
      swRead1 = 0; // tsw1만 1로 만들고 50에서 다시 0으로 .. void loop에서 down99가 실행
    }
  }

  if(digitalRead(sw2) == 0) // 버튼2
  {
    ++swRead2;
    if(swRead2 == 50)
    {
      *psw2 = 1;
      swRead2 = 0;
    }
  }
}

void fastBlink(int num, int ms, int mode)
{
  int i=0, j=0;
  int fndValue[2];
  fndValue[0] = (num/1)%10; // 53이면 53%10 = 5 ... 3  일의자리
  fndValue[1] = (num/10)%10; // 5&10 = 0 ... 5         십의자리
  for(i=0; i<(ms/10); i++)
  {
    for(j=0; j<2; j++) // 1바퀴에 10ms필요
    {
      FND_alloff(); // 잔상방지
      digitalWrite(11-j, 1); // 1바퀴 우측fnd, 2바퀴 좌측fnd
      decord(fndValue[j]); // 1바퀴 우측 일의자리, 2바퀴 좌측 십의자리
      delay(5);
    }

    if(mode == 1 && digitalRead(sw1) == 1) // 모드가 1이면서 스위치1를 떼면
    {
      RGB_alloff();
      digitalWrite(R, 1); // 적색점등
      return;
    }
    if(mode == 2 && digitalRead(sw2) == 1) // 모드가 2이면서 스위치2를 떼면
    {
      RGB_alloff();
      digitalWrite(R, 1); // 적색점등
      return;
    }
  }
}

void down99() // sw2, sw3 무시, sw1 떼면 현재값 유지 + 적색점등
{
  int i=0;
  ALL_off();
  for(i=100; i>0; i--)
  {
    if((i%2) == 0) // 동작 1-1
      digitalWrite(B, 1);
    else
       RGB_alloff();
    nowNum = i-1; // 99부터 시작이기에 i-1로 시작
    fastBlink(i-1, 500, 1); // 동작 1-3을 위한 모드1
    if(digitalRead(sw1) == 1) // fastBlink에서 스위치 떨어짐을 감지하면 탈출
      return;
  }
  fastBlink(nowNum, 500, 1); // 0.5+0.5 99중에 1초
  over(); // 동작 1-4 탈출 못하면 동작3
  TSW_alloff();
}

void up99() // sw1, sw3 무시, sw2 떼면 현재값 유지 + 적색점등
{
  int i=0;
  ALL_off();
  for(i=0; i<100; i++)
  {
    if((i%2) == 0) // 동작2-1
      digitalWrite(G, 1);
    else
      RGB_alloff();
    nowNum = i;
    fastBlink(i, 500, 2); // 동작 2-3을 위한 모드2
    if(digitalRead(sw2) == 1) // fastBlink에서 스위치 떨어짐을 감지하면 탈출
      return;
  }
  fastBlink(nowNum, 500, 1); // 0.5+0.5 99중에 1초
  over(); // 동작 2-4 탈출 못하면 동작3
  TSW_alloff();
}

void over() // 모든 스위치 입력 무시
{
  int i=0;
  ALL_off();
  for(i=0; i<2; i++) // 동작 3-1 
  {
    fastBlink(0, 1000, 0);
    fastBlink(99, 1000, 0);
  }
  FND_alloff();
  
  for(i=3; i<6; i++) // 동작 3-1 
  {
    digitalWrite(i, 1);
    delay(1000);
    RGB_alloff();
  }
  delay(1000);

  nowNum = 50; // 동작 3-2
  digitalWrite(R, 1);
  TSW_alloff();
}

void reset() // 모든스위치 입력 무시 모드 0
{
  int i=0, j=0;
  ALL_off();
  for(i=0; i<2; i++) // 초기화-1
  {
    fastBlink(88, 1000, 0);
    FND_alloff();
    delay(1000);
  }
  nowNum = 50;

  for(i=0; i<2; i++) // 초기화-2
  {
    for(j=4; j<6; j++)
    {
      digitalWrite(j, 1);
      fastBlink(nowNum, 1000, 0);
      RGB_alloff();
    }
  }
  digitalWrite(R, 1); // 초기화-3은 void loop에서 실행중으로
  TSW_alloff();
} 