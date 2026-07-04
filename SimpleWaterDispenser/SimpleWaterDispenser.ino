
// 项目名称：综合实验2——状态机实验：简易饮水机功能模拟设计

#include "Timer.h"

int current_state=0;                                                             // current_states: 0,1,2

const int lock_button_pin=PUSH1, water_button_pin = PUSH2;                       // pins that the lock_function and water_function are attached to
const int button_checked[3]={lock_button_pin,water_button_pin,water_button_pin}; // button in need of check , determined by current_state
int button_state=1,last_state=1;                                                 // current and previous state of the checked button

bool f_timing=0,r_timing=0;                                                      // whether forward/retreat timer is on
unsigned int f_clockcnt=0,r_clockcnt=0;                                          // forward/retreat counter for its timing function

const int f_threshold[3]={151,1,1};                                              // forward threshold for T=3s/0s , determined by current_state
const int r_threshold=151;                                                       // retreat threshold for T=3s

volatile int transfer_flag=0;                                                    // whether current_state needs changing now ( forward or retreat)
const int r_start_timing[3]={1,0,0};                                             // whether to start timing when current_state is transferred

const int lock_state_pin=RED_LED, water_state_pin=GREEN_LED;                     // pins that operates the function-showing leds
const int state_value[3][2]={ {1,0},{0,0},{0,1} };                               // function-showing led states that are determined by current_state


void setup() {
  pinMode(lock_button_pin, INPUT_PULLUP);pinMode(water_button_pin, INPUT_PULLUP);// initiate buttons that receives customers' signals
  pinMode(lock_state_pin, OUTPUT);pinMode(water_state_pin, OUTPUT);              // initiate function-showing leds
  SetTimer(isrTimer,20);                                                         // initiate the timers, set T=20ms
}

inline bool timing_condition(){
   if(button_checked[current_state]==lock_button_pin && !button_state && last_state)return 1;     // detect 3s continuous button push(lock_button_pin)
   if(button_checked[current_state]==water_button_pin && button_state && !last_state)return 1;    // detect instant button push(water_button_pin)
   return 0;
}

void isrTimer(void){
   button_state = digitalRead(button_checked[current_state]);          // read current button state
   if(button_state!=last_state)                                        // detect button_state changed
      f_timing=timing_condition(),f_clockcnt*=f_timing;                // change f_timing accordingly; reset f_clockcnt if needed
   last_state = button_state;                                          // update button_state

   if(f_timing && ++f_clockcnt==f_threshold[current_state])            // judging current_state 0->1 | 1->2 | 2->0 forward
      transfer_flag=1;                                                 // carry (current_state+=1)%=3 flag to loop part
   if(r_timing && ++r_clockcnt==r_threshold)                           // judging current_state 1->0 retreat
      transfer_flag=-1;                                                // carry (current_state-=1)%=3 flag to loop part
}

void loop() {

    digitalWrite(lock_state_pin,state_value[current_state][0]);        // write lock_state with corresponding value
    digitalWrite(water_state_pin,state_value[current_state][1]);       // write water_state with corresponding value

    if(transfer_flag){                                                 // detect current_state needs changing
      f_timing=0;f_clockcnt=0;                                         // reset f_timer
      r_timing=r_start_timing[current_state];r_clockcnt=0;             // reset r_timer
      (current_state+=transfer_flag)%=3;                               // transfer current_state
      transfer_flag=0;                                                 // reset transfer_flag
      last_state=digitalRead(button_checked[current_state]);           // reset last_state
    }
}
