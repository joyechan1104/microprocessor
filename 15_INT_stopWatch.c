#include <io.h>
#include <delay.h>

void FndControl();
void PutDecimal(unsigned short inVal);

unsigned short val = 0; // fnd에 출력시킬 값
unsigned char mode = 1; // 전원인가시 시작
unsigned int cnt = 0; // 1ms마다 1씩 증가시키는 카운터
unsigned char fndDispVal[4]; // fnd에 숫자를 출력시키기 위한 숫자
const unsigned char fndOn[4] = {0x01, 0x02, 0x04, 0x08}; // fnd에 출력시킬 신호선
const unsigned char fndHexDisp[16]
= { 0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x27, 
    0x7F, 0x6F, 0x77, 0x7C, 0x39, 0x5E, 0x79, 0x71};
          
interrupt [EXT_INT4] void Extlntr4() // 인터럽트 함수 버튼4
{
   mode = !mode; // 누르면 일시정지, 다시 누르면 재생
}
interrupt [EXT_INT5] void Extlntr5() // 인터럽트 함수 버튼5
{
    val = 0; // 출력시킬 값을 초기화
    cnt = 0; // 카운트도 다시 0부터
    PORTA = 0x00; // LED 다꺼지기
}

void main(void)
{
    SREG = 0x80; // 상태레지스터 최상위 비트를 1로해야 인터럽트 활성화
    EIMSK = 0x30; // 외부 인터럽트 PINE.4, PINE.5를 설정 00110000
    EICRB = 0x0A; // 0x01 <- 00000001 이면 핀4는 누를때와 뗄때 핀5는 누르는 동안 인터럽트가 적용된다.
                 // ISC4, ISC5: 00 LOW 상태에서 인터럽트 발생,              0x00: 0000 누르는 동안 계속 인터럽트 발생
                 // ISC4, ISC5: 01 falling, rising edge에서 인터럽트 발생 0x05: 0101 버튼 누를때와 뗄때 인터럽트 발생
                 // ISC4, ISC5: 10 falling edge에서 인터럽트 발생         0x0A: 1010 버튼 누를때 인터럽트 발생
                 // ISC4, ISC5: 11 rising edge에서 인터럽트 발생          0x0F: 1111 버튼을 뗄때 인터럽트 발생
                                  
    DDRA = 0xFF; // 엘이디를 모두 출력 
    DDRC = 0xFF; 
    DDRG = 0x0F;                  
    PORTA = 0x00;
     
    while (1) 
    { 
        delay_ms(1); 
        ++ cnt; 
        if((cnt%1000) == 0) // 1초마다
        { 
            if(mode == 1) // 만약 모드가 1이면 1씩 증가
                ++ val;
            if(val > 9999) // 9999가 넘어가면 다시 1로 초기화
                val = 0; 
            PutDecimal(val); // 1초마다 풋데시말 실행
            PORTA = val; // LED에 현재숫자 대입
        } 
        if((cnt%5) == 0) // 5ms마다 뿌려주기
            FndControl(); 
    }
}

void FndControl()
{ 
    static unsigned char pos = 0; 
    PORTG = 0; 
    PORTC = fndDispVal[pos]; 
    PORTG = fndOn[pos]; 
    pos = (++pos)%4; 
}
void PutDecimal(unsigned short inVal)
{ 
    unsigned char i; 
    for (i = 0; i < 4; i ++) 
    { 
        fndDispVal[i] = fndHexDisp[inVal % 10]; 
        inVal = inVal / 10; 
    }
}