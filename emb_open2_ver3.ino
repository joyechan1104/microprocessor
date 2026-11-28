// ctrl + t : 자동들여쓰기
// ctrl + f, F3 찾기, 이름바꾸기

#define sw1 0
#define sw2 1
#define sw3 2
#define R 3
#define G 4
#define B 5

unsigned int cnt = 0;     // 10ms 마다 1씩 증가
unsigned int nowNum = 0;  // 현재 출력 숫자
char tsw1, tsw2;

void RGB_alloff();                          // 램프불끄기
void FND_alloff();                          // 세그먼트끄기
void TSW_alloff();                          // 스위치변수 쵝화
void ALL_off();                             // 그냥 다 끄기
void checkKeyIn(char *psw1, char *psw2);    // 버튼누름감지
void decord(int num);                       // 디코딩
void fastBlink(int num, int ms, int mode);  // 세그먼트 출력
void down99();                              // 동작1
void up99();                                // 동작2
void over();                                // 동작3
void reset();                               // 초기화동작

void setup() 
{
  pinMode(0, INPUT);    // sw1 풀업저항 안누르면1 누르면0
  pinMode(1, INPUT);    // sw2
  pinMode(2, INPUT);    // sw3
  pinMode(3, OUTPUT);   // R
  pinMode(4, OUTPUT);   // G
  pinMode(5, OUTPUT);   // B
  pinMode(6, OUTPUT);   // 2^0
  pinMode(7, OUTPUT);   // 2^1
  pinMode(8, OUTPUT);   // 2^2
  pinMode(9, OUTPUT);   // 2^3
  pinMode(10, OUTPUT);  // 좌측세그먼트 십의자리
  pinMode(11, OUTPUT);  // 우측세그먼트 일의자리
  reset();
}

void loop() 
{
  fastBlink(nowNum, 10, 0); // 10ms마다 갱신
  ++cnt; // 10ms마다 1씩증가
  if ((cnt % 2) == 0) // cnt를 2로 나눈 나머지가 0이라면: 20ms마다 실행
  {
    checkKeyIn(&tsw1, &tsw2);
    if (tsw1 == 1)
      down99();
    else if (tsw2 == 1)
      up99();
    else if (digitalRead(sw3) == 0) // sw3을 누르면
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
  static unsigned char swRead1, swRead2;  // 함수탈출해도 값유지
  if (digitalRead(sw1) == 0) 
  {
    ++swRead1;
    if (swRead1 == 50)  // 20ms * 50회 = 1000ms
    {
      *psw1 = 1;        // *psw1이 가리키는 tsw1은 1이된다.
      swRead1 = 0; // 다시누르면 50되야하니
    }
      
  }
  if (digitalRead(sw2) == 0) 
  {
    ++swRead2;
    if (swRead2 == 50)
    {
      *psw2 = 1;  // *psw2가 가리키는 tsw2는 1이된다.
      swRead2 = 0;
    }  
  }
}

void decord(int num) 
{
  digitalWrite(6, (num >> 0) & 1);  // 1011 >> 0 -> 1011 & 1 -> 1
  digitalWrite(7, (num >> 1) & 1);  // 1011 >> 1 -> 0101 & 1 -> 1
  digitalWrite(8, (num >> 2) & 1);  // 1011 >> 2 -> 0010 & 1 -> 0
  digitalWrite(9, (num >> 3) & 1);  // 1011 >> 3 -> 0001 & 1 -> 1
}

void fastBlink(int num, int ms, int mode) 
{
  int i = 0, j = 0;
  int fndValue[2];
  fndValue[0] = (num / 1) % 10; // 일의자리
  fndValue[1] = (num / 10) % 10; // 십의자리
  for(i=0; i<(ms/10); i++)
  {
    for(j=0; j<2; j++) // 1바퀴 10ms
    {
      FND_alloff(); // 잔상방지
      decord(fndValue[j]);
      digitalWrite(11-j, 1);
      delay(5);
    }
    if(mode == 1 && digitalRead(sw1) == 1) // 동작 1-3
    {
      RGB_alloff();
      digitalWrite(R, 1);
      return;
    }
    else if(mode == 2 && digitalRead(sw2) == 1) // 동작 2-3
    {
      RGB_alloff();
      digitalWrite(R, 1);
      return;
    }
  }
}

void down99() // 동작1
{
  int i=0;
  ALL_off();
  for(i=100; i>0; i--)
  {
    if((i%2) == 0) // 동작 1-1
      digitalWrite(B, 1);
    else
      RGB_alloff();
    nowNum = i-1; // 현재숫자는 99부터 시작이므로 i-1
    fastBlink(i-1, 500, 1); // 모드1로
    if(digitalRead(sw1) == 1) // 동작1-3
      return;
  }
  fastBlink(nowNum, 500, 1); // 동작 1-4 00되서 0.5초 돌면 추가로 00 0.5초
  over();
  TSW_alloff(); // 버튼누름 감지된 잔여 찌꺼기 제거
}

void up99() // 동작2
{
  int i=0;
  ALL_off();
  for(i=0; i<100; i++)
  {
    if((i%2) == 0) // 동작 2-1
      digitalWrite(G, 1);
    else
      RGB_alloff();
    nowNum = i; // 현재숫자는 0부터 시작
    fastBlink(i, 500, 2); // 모드2로
    if(digitalRead(sw2) == 1) // 동작2-3
      return;
  }
  fastBlink(nowNum, 500, 2); // 동작 2-4 99되서 0.5초 돌면 추가로 99 0.5초
  over();
  TSW_alloff();
}

void over() // 동작3
{
  int i=0;
  ALL_off();
  for(i=0; i<2; i++) // 동작 3-1
  {
    fastBlink(0, 1000, 0);
    fastBlink(99, 1000, 0);
  }
  FND_alloff();
  for(i=3; i<6; i++)
  {
    digitalWrite(i, 1);
    delay(1000);
    RGB_alloff();
  }
  delay(1000);
  nowNum = 50; // 동작3-2
  digitalWrite(R, 1);
}

void reset()
{
  int i=0;
  ALL_off();
  for(i=0; i<2; i++) // 동작 초기화-1
  {
    fastBlink(88, 1000, 0);
    FND_alloff();
    delay(1000);
  }
  for(i=0; i<2; i++) // 동작 초기화-2
  {
    digitalWrite(G, 1);
    delay(1000);
    RGB_alloff();
    digitalWrite(B, 1);
    delay(1000);
    RGB_alloff();
  }
  nowNum = 50; // 동작 초기화-3
  digitalWrite(R, 1);
}