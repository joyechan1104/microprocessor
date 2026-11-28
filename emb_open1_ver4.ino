#define sw1 0
#define sw2 1
#define sw3 2
#define R 3
#define G 4
#define B 5

unsigned int cnt=0;
unsigned int nowNum = 0;
char tsw1, tsw2;
char goToReset=0;

void RGB_alloff();
void FND_alloff();
void TSW_alloff();
void ALL_off();
void checkKeyIn(char *psw1, char *psw2);
void decord(int num);
void fastBlink(int num, int ms, int mode);
void up99(); // 동작1
void down99(); // 동작2
void phase(); // 동작3
void reset(); // 초기화동작

void setup()
{
  pinMode(0, INPUT); // sw1 풀업저항 안누르면1, 누르면0
  pinMode(1, INPUT); // sw2
  pinMode(2, INPUT); // sw3
  pinMode(3, OUTPUT); // R
  pinMode(4, OUTPUT); // G
  pinMode(5, OUTPUT); // B
  pinMode(6, OUTPUT); // 2^0
  pinMode(7, OUTPUT); // 2^1
  pinMode(8, OUTPUT); // 2^2
  pinMode(9, OUTPUT); // 2^3
  pinMode(10, OUTPUT); // 좌측세그먼트 십의자리
  pinMode(11, OUTPUT); // 우측세그먼트 일의자리
  reset();
}

void loop() 
{
  fastBlink(nowNum, 10, 0);
  ++cnt;
  if((cnt%2) == 0)
  {
    checkKeyIn(&tsw1, &tsw2); // 20ms마다 실행
    if(tsw1 == 1)
      up99();
    if(tsw2 == 1)
      down99();
    if(goToReset == 1)
      reset();
  }
}

void RGB_alloff()
{
  digitalWrite(R, 0);
  digitalWrite(G, 0);
  digitalWrite(B, 0);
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

void checkKeyIn(char *psw1, char *psw2)
{
  static unsigned char swRead1, swRead2;
  static unsigned char firstSkeep;
  if(swRead1 == 0xFF) // 전원인가시 실행 방지용
    firstSkeep = 1;

  swRead1 <<= 1; // 버튼을 누르면 11111110 0xFE -> 0.16초후 0x00 -> 눌렀다 떼면 00000001 0x01이 된다.
  if(digitalRead(sw1) == 1) // 버튼이 안눌린 상태
    swRead1 |= 1; // 0.16ms만에 0xFF가 된다.
  if(firstSkeep == 1 && swRead1 == 0x01) // 전원인가후 한바퀴 돌고 버튼을 떼면
    *psw1 = 1; // tsw1은 1이된다.

  swRead2 <<= 1; 
  if(digitalRead(sw2) == 1)
    swRead2 |= 1; 
  if(firstSkeep == 1 && swRead2 == 0x01)
    *psw2 = 1; // tsw2은 1이된다.
}

void decord(int num)
{
  digitalWrite(6, (num>>0) & 1); // 0110 >> 0 = 0110, 0110 & 1 = 0
  digitalWrite(7, (num>>1) & 1); // 0110 >> 0 = 0011, 0011 & 1 = 1
  digitalWrite(8, (num>>2) & 1); // 0110 >> 0 = 0001, 0001 & 1 = 1
  digitalWrite(9, (num>>3) & 1); // 0110 >> 0 = 0000, 0000 & 1 = 0
}

void fastBlink(int num, int ms, int mode)
{
  int i=0, j=0;
  int fndValue[2];
  fndValue[0] = (num/1)%10; // 64 / 1 = 64, 64 % 10 = 6...4 일의자리
  fndValue[1] = (num/10)%10; // 64 / 10 = 6, 6 % 10 = 0..6 십의자리
  for(i=0; i<(ms/10); i++)
  {
    for(j=0; j<2; j++) // 1바퀴에 10ms
    {
      FND_alloff(); // 잔상방지
      decord(fndValue[j]); // 1바퀴 일의자리, 2바퀴 십의자리
      digitalWrite(11-j, 1); // 1바퀴 우측일의자리, 2바퀴 좌측십의자리
      delay(5);
    }
    checkKeyIn(&tsw1, &tsw2); // 동작3 실행용
    if(mode == 1 && tsw1 == 1) // 동작1이면서 sw1을 눌렀다 떼면
      phase();
    else if(mode == 2 && tsw2 == 1) // 동작2면서 sw2를 눌렀다 떼면
      phase();
    else if(mode != 0 && digitalRead(sw3) == 0) // 모드가 0이 아니면서 스위치3을 누르면
    {
      ALL_off();
      goToReset = 1;
      return;
    }

    if(mode == 1 && tsw2 == 1) // 동작1이면서 sw2을 눌렀다 떼면
      return;
    else if(mode == 2 && tsw1 == 1) // 동작2면서 sw1를 눌렀다 떼면
      return;
      
  }
}

void up99() // 동작1
{
  int i=0;
  ALL_off();
  fastBlink(88, 2000, 1); // 동작1-1
  digitalWrite(G, 1);
  fastBlink(0, 500, 1);
  RGB_alloff();
  digitalWrite(R, 1);
  fastBlink(0, 500, 1);
  RGB_alloff();

  for(i=0; i<100; i++)
  {
    if((i%2) == 0) // 동작 1-2
      digitalWrite(B, 1);
    else
      RGB_alloff();
    nowNum = i; // 일지정지 로직용
    fastBlink(i, 500, 1);
    if(digitalRead(sw3) == 0 || tsw2 == 1) // 스위치 3을 누르거나 스위치 2를 눌렀다 떼면 탈출
      return;
  }
  TSW_alloff();
}

void down99() // 동작2
{
  int i=0;
  ALL_off();
  fastBlink(88, 2000, 2); // 동작2-1
  digitalWrite(B, 1);
  fastBlink(0, 500, 2);
  RGB_alloff();
  digitalWrite(R, 1);
  fastBlink(0, 500, 2);
  RGB_alloff();

  for(i=100; i>0; i--)
  {
    if((i%2) == 0) // 동작 2-2
      digitalWrite(G, 1);
    else
      RGB_alloff();
    nowNum = i-1; // 100부터 시작이므로 99를 저장하기 위해 i-1
    fastBlink(i-1, 500, 2);
    if(digitalRead(sw3) == 0 || tsw1 == 1)
      return;
  }
  TSW_alloff();
}

void phase() // 동작3 모든스위치 입력 무시
{
  int i=0;
  ALL_off();
  for(i=0; i<2; i++) // 동작3-1
  {
    fastBlink(nowNum, 2000, 0);
    FND_alloff();
    delay(2000);
  }
  for(i=0; i<2; i++) // 동작3-2
  {
    digitalWrite(R, 1);
    delay(2000);
    RGB_alloff();
    delay(2000);
  }
  TSW_alloff();
}

void reset() // 초기화동작
{
  int i=0;
  ALL_off();
  goToReset = 0; // 연속실행 방지

  for(i=0; i<2; i++) // 초기화-1
  {
    fastBlink(88, 1000, 0);
    FND_alloff();
    delay(1000);
  } // 그리고 00을 표시
  nowNum = 0;

  for(i=3; i<6; i++) // 초기화-2
  {
    digitalWrite(i, 1);
    fastBlink(nowNum, 1000, 0);
    RGB_alloff();
  }
  fastBlink(nowNum, 1000, 0); // 1초 소등
  digitalWrite(R, 1); // 적색점등
  TSW_alloff();
} // 끝나면 void loop에서 계속 돈다