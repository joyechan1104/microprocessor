#define sw1 0
#define sw2 1
#define sw3 2
#define R 3
#define G 4
#define B 5

char tsw1, tsw2; // 버튼변수
unsigned int nowNum=0; // 현재숫자
unsigned int cnt=0; // 카운트
unsigned int goToReset=0;

void RGB_alloff(); // 램프끄기
void FND_alloff(); // FND끄기
void TSW_alloff(); // 버튼인식끄기
void checkKeyIn(char *psw1, char *psw2); // 버튼누름감지
void decord(int num); // 디코딩
void fastBlink(int unm, int ms, int mode); // FND에 숫자와 신호 쏘기
void up99(); // 동작1
void down99(); // 동작2
void phase(); // 동작3
void reset(); // 초기화동작

void setup() 
{
  pinMode(0, INPUT); // sw1 풀업 누르면 0
  pinMode(1, INPUT); // sw2 안누르면 1
  pinMode(2, INPUT); // sw3
  pinMode(3, OUTPUT); // R
  pinMode(4, OUTPUT); // G
  pinMode(5, OUTPUT); // B
  pinMode(6, OUTPUT); // 2^0
  pinMode(7, OUTPUT); // 2^1
  pinMode(8, OUTPUT); // 2^2
  pinMode(9, OUTPUT); // 2^3
  pinMode(10, OUTPUT); // 10의자리 좌측
  pinMode(11, OUTPUT); // 1의자리 우측
  reset();
}

void loop() 
{
  fastBlink(nowNum, 10, 0);
  ++cnt;
  if((cnt%2) == 0) // !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!! 20이라 적으니 안되지
  {
    checkKeyIn(&tsw1, &tsw2);
    if(tsw1 == 1)
    {
      tsw1 = 0;
      up99();
    }
    else if(tsw2 == 1)
    {
      tsw2 = 0;
      down99();
    }
    else if(goToReset == 1)
    {
      goToReset = 0;
      reset();
    }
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

void checkKeyIn(char *psw1, char *psw2)
{
  static unsigned char swRead1, swRead2;
  static unsigned char firstSkeep; // 전원인가시 스킵용
  if(swRead1 == 0xFF) // 1, 2공통 전원인가시 실행 방지
    firstSkeep = 1;

  swRead1 = swRead1 << 1; // 1칸씩 비트 좌로 밀기
  if(digitalRead(sw1) == 1) // 푸시버튼을 안누른 상태라면
    swRead1 = swRead1 | 0x01; // 0.16초만에 0xFF로 채워버리기 누르면 11111110 떼면 00000001
  if(firstSkeep == 1 && swRead1 == 1) // 전원 인가후에 버튼을 떼면
    *psw1 = 1; // *psw1 가리키는곳 즉 tsw1은 1이된다. 

  swRead2 <<= 1;
  if(digitalRead(sw2) == 1)
    swRead2 |= 0x01;
  if(firstSkeep == 1 && swRead2 == 1)
    *psw2 = 1;
}

void decord(int num)
{
  digitalWrite(6, (num>>0) & 0x01); // 1001 & 1 == 1
  digitalWrite(7, (num>>1) & 0x01); // 100 & 1 == 0
  digitalWrite(8, (num>>2) & 0x01); // 10 & 1 == 0
  digitalWrite(9, (num>>3) & 0x01); // 1 & 1 == 0
}

void fastBlink(int num, int ms, int mode) // 출력할숫자, 딜레이시간, 모드
{
  int FND_value[2];
  unsigned int i=0, j=0;
  FND_value[0] = (num/1)%10; // 75/1 = 75, 75%10 ... 5
  FND_value[1] = (num/10)%10; // 75/10 = 7, 75%10 ... 7
  for(i=0; i<(ms/10); i++) // 1000/10 == 100 바퀴 
  {
    for(j=0; j<2; j++) // 1cycle 10ms
    {
      FND_alloff(); // 잔상방지
      digitalWrite(11-j, 1); // 1바퀴 우측, 2바퀴 좌측
      decord(FND_value[j]); // 1바퀴 일의자리. 2바퀴 십의자리
      delay(5);
    }
    checkKeyIn(&tsw1, &tsw2);
    if(mode == 1 && tsw1 == 1) // 동작1일때 버튼1을 눌렀다 떼면
    {
      tsw1 = 0;
      phase();
    }
    else if(mode == 2 && tsw2 == 1) // 동작2일때 버튼2을 눌렀다 떼면
    {
      tsw2 = 0;
      phase();
    }
    else if(mode != 0 && digitalRead(sw3) == 0) // 모드가0이 아니며 버튼3을 누르면
    {
      goToReset = 1;
      return;
    }
  }
}

void up99()
{
  int i=0;
  RGB_alloff(); // 일단끄기
  FND_alloff();
  fastBlink(88, 2000, 1); // 동작1-1
  digitalWrite(G, 1);
  fastBlink(0, 500, 1);
  RGB_alloff();
  digitalWrite(R, 1);
  fastBlink(0, 500, 1);
  RGB_alloff();
  for(i=0; i<100; i++) // 동작 1-2
  {
    if((i%2) == 0) 
      digitalWrite(B, 1);
    else
      RGB_alloff();
    nowNum = i; // 일시정지 로직용
    fastBlink(i, 500, 1);
    if(goToReset == 1) // 버튼3누르면 탈출
      return;
  }
  TSW_alloff(); // 동작중 눌려서 1이된 버튼 리셋
}

void down99()
{
  int i=0;
  RGB_alloff(); // 일단끄기
  FND_alloff();
  fastBlink(88, 2000, 2); // 동작2-1
  digitalWrite(B, 1);
  fastBlink(0, 500, 2);
  RGB_alloff();
  digitalWrite(R, 1);
  fastBlink(0, 500, 2);
  RGB_alloff();
  for(i=100; i>0; i--) // 동작 2-2
  {
    if((i%2) == 0) 
      digitalWrite(G, 1);
    else
      RGB_alloff();
    nowNum = i-1; // 100-1, 99부터 1-1, 0까지
    fastBlink(i-1, 500, 2);
    if(goToReset == 1) // 버튼3누르면 탈출
      return;
  }
  TSW_alloff(); // 동작중 눌려서 1이된 버튼 리셋
}

void phase()
{
  RGB_alloff();
  FND_alloff();
  int i=0;
  for(i=0; i<2; i++) // 동작3-1
  {
    fastBlink(nowNum, 2000, 0);
    FND_alloff();
    delay(2000);
  }
  for(i=0; i<2; i++)
  {
    digitalWrite(R, 1);
    delay(2000);
    RGB_alloff();
    delay(2000);
  }
  TSW_alloff();
} // 동작완료후 이어서 진행..

void reset()
{
  int i=0;
  RGB_alloff();
  FND_alloff();
  for(i=0; i<2; i++) // 초기화-1
  {
    fastBlink(88, 1000, 0);
    FND_alloff();
    delay(1000);
  }
  nowNum = 0;
  for(i=3; i<6; i++) // 초기화-2
  {
    digitalWrite(i, 1);
    fastBlink(nowNum, 1000, 0);
    RGB_alloff();
  }
  digitalWrite(R, 1); // 초기화-3 적색점등 현재숫자0
  TSW_alloff();
}
























