sbit West_Green at RA0_bit;
sbit West_Yellow at RB1_bit;
sbit West_Red at RB2_bit;
sbit South_Green at RB3_bit;
sbit South_Yellow at RB4_bit;
sbit South_Red at RB5_bit;
sbit South_seg_tens at RB7_bit;
sbit South_seg_units at RB6_bit;
sbit West_seg_tens at RD5_bit;
sbit West_seg_units at RD4_bit;
sbit West_South at RA1_bit;


#define AUTO
#define MANUAL 1
#define WEST_GREEN 2
#define WEST_YELLOW 3
#define SOUTH_GREEN 4
#define SOUTH_YELLOW 5
#define TIMER 50

volatile unsigned char tens_south = 0;
volatile unsigned char units_south = 0;
volatile unsigned char tens_west = 0;
volatile unsigned char units_west = 0;
volatile bit  digit_slct ;

signed char i;
char state = WEST_GREEN ;
char mode = AUTO;

void Seg_Off(){
      South_seg_tens = 0;
      South_seg_units = 0;
      West_seg_tens = 0;
      West_seg_units = 0;
}

void interrupt(){

        if(INTCON.T0IF == 1){
               Seg_Off() ;
               if(digit_slct == 0){

                       portc = tens_south;
                       portd =(portd & 0xF0) |( tens_west & 0x0F);      // portd & 11110000
                                                                 // tens_w &
                       South_seg_tens = 1;
                       West_seg_tens = 1;
                      digit_slct = 1;
        }
        else{
                portc = units_south;
                portd = (portd & 0xF0) |( units_west & 0x0F);
                South_seg_units = 1;
                West_seg_units = 1;
                digit_slct = 0;
}
        TMR0 = TIMER;
        INTCON.T0IF = 0;
        }
        if(INTF_bit == 1){
                INTF_bit = 0;
                if(mode == AUTO){
                mode = MANUAL;}
        else{mode = AUTO;}
                }
                }
                

void Set_Count(char south , char west)   {

     char ts = south / 10 ;
     char us = south % 10 ;
     char tw = west / 10 ;
     char uw = west % 10 ;



    GIE_bit = 0;
    tens_south = ts;
     units_south= us;
    tens_west = tw;
    units_west = uw;
    GIE_bit = 1;
}


void Set_Lights(char wg,char wy,char wr,char sg , char sy, char sr){
      West_Green = wg;
      West_Yellow = wy;
      West_Red =wr;
      South_Green = sg  ;
      South_Yellow =sy ;
      South_Red = sr ;}




void W_green() {
       Set_Lights(1,0,0,0,0,1);
      state =WEST_GREEN;
      for(i=23; i > 3 ; i--){
                Set_Count(i,i-3);
                delay_ms(1000);
}
}

void W_yellow(){
        Set_Lights(0,1,0,0,0,1);
        state = WEST_YELLOW;

        for(i=3; i >0 ; i--){
                  Set_Count(i,i);
                  delay_ms(1000);
}
}
void S_green(){
        Set_Lights(0,0,1,1,0,0);
        state = SOUTH_GREEN;

        for(i=15; i > 3; i--){
                   Set_Count(i-3,i);
                   delay_ms(1000);}
}

void S_yellow(){
        Set_Lights(0,0,1,0,1,0);
        state = SOUTH_YELLOW;
        for(i=3; i >0 ; i--){
                Set_Count(i,i);
                delay_ms(1000);
}

}
void Auto(){
    TMR0IE_bit = 1;
    TMR0 = TIMER;
    INTCON.T0IF = 0;
    if(state == SOUTH_YELLOW || state == WEST_GREEN)
{
    W_green();

    if(mode == MANUAL) return;

    W_yellow();

    if(mode == MANUAL) return;

    S_green();

    if(mode == MANUAL) return;

    S_yellow();

    if(mode == MANUAL) return;
}
else
{
    S_green();

    if(mode == MANUAL) return;

    S_yellow();

    if(mode == MANUAL) return;

    W_green();

    if(mode == MANUAL) return;

    W_yellow();

    if(mode == MANUAL) return;
}

}

void Manual() {
        TMR0IE_bit = 0;
       Seg_Off();
        while(West_South == 1 ){
        if(mode == AUTO){return;}}
        while(West_South == 0){TMR0IE_bit = 1;};

    if(state ==  WEST_GREEN  || state == WEST_YELLOW ){
             if(state != WEST_YELLOW  ){
                      W_yellow();}
             Set_Lights(0,0,1,1,0,0);
              state = SOUTH_GREEN ;
}
    else if(state ==  SOUTH_GREEN || state ==  SOUTH_YELLOW){
                  if( state !=  SOUTH_YELLOW ){
                      S_yellow(); }
                    Set_Lights(1,0,0,0,0,1);
                  state = WEST_GREEN    ;
}


}

void main() {
      digit_slct=0;
      adcon1 = 0x06;
      trisd = 0b00000000;
      trisb = 0b00000001;
      trisc = 0b00000000;
      trisa.RA0 = 0;
      trisa.RA1 = 1;
      
       Option_Reg = 0b10000101;
       TMR0 =TIMER;
       INTCON.T0IF = 0;
       TMR0IE_bit = 1;
       
      INTE_BIT = 1;
      INTEDG_bit = 1;
      GIE_bit = 1  ;
      while(1){
            if(mode == AUTO){
                Auto();
            }
            else
                Manual();
            } }