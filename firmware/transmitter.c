/* Transmitter Version */

// Header File
#include <stm32f10x.h>

// PreProcessor
#define MAX_CHECKS 10   // # Checks before a switch is debounced
#define Time_Over 0x0   // Disable Time Over Function
#define How_Long_For_Press_Star 6     // Longer, than have to press # Longer

// Define Variable
u32 dot_row,dot_col2,dot_col1; // Unsigned 32 Bit row,col for Dot-Matrix, col2 : Left Dot col1 : Right Dot
u32 dot_row_default,dot_col_default;// Unsigned 32 Bit row,col for Dot-Matirx(Dafault)
u32 key_index,key_row,key_col,col_scan; // Unsigned 32 Bit row,col for Key-Scan
u32 Debounced_State; // Debounced state of the switches
u32 State[MAX_CHECKS]; // Array that maintains bounce Status
u32 Index; // Pointer into State
u32 i,a,m; // m : Data related Paramter
u32 data[10] = {0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF}; // Not press : 0xFF
u32 Function_flag[13]; // To move to Function
u32 Long_Press,Long_Press_Yes; // To Check # is longly pressed
u32 dot_row_default,dot_col_default; // Dot Matrix row,column
u32 Call_by_Function[13]; // To check in timer3 that which function will use timer

//
u32 Inital_Time[6] = {1,2,0,0,0,0};
u32 Time[6]; // Time that is setted
u32 Temperature[3]; // For Test
u32 Is_Time_Setted; // 1 : Time is setted, 0 : Time is not Setted.
// Variable for Timer 2
u32 Number_of_Data; 
u32 Data_to_Show[10];
u32 u3,u2,u1,u0;
u32 Count;
u32 Count_Scroll_How_Many;
u32 dot_col_Temp;
u32 Count_Setted;
//
u32 z; // Time related Paramter
//
u32 Password[8] = {0,0,0,0,0,0,0,0}; // Min 4 ~ Max 8
u32 Password_Check[8]; // Min4 ~ Max 8
u32 t; // Password_Check Related Parameter
u32 Is_Password_Setted;
u32 Password_True;
u32 Password_False_Times;
u32 Password_Lock;
//
u32 Long_Press_Check_Count_On;
u32 Long_Press_Check_Count;
u32 g; // Password related Parameter

u32 Debug_trans;

// Main Function

int main(void){
    ///////////////Conifugariton/////////////

    // PB8~PB15 is for Key Scanning(GPIO Configuration)
    // PD0~PD7 is for Dot Matrix Row
    // PA1,PB2~PB3,PA4~PA12,PC8~PC11 is for Dot Matrix Column
    // PB0 is for ADC
    // PB6~PB7 is for USART1 Tx,Rx

    // Clock Enable through Bus
        RCC->APB2ENR |= 0x4A3D; // Enable USART1, Timer1, ADC1, GPIO(D,C,B,A), AFIO
        RCC->APB1ENR |= 0x5; // Enable Timer4, Timer2
        
    // Timer 1 Configuration (20ms)
        TIM1->CR1 = 0x00;
        TIM1->CR2 = 0X00;
        TIM1->PSC = (1000-1);
        TIM1->ARR = (1440-1);

        TIM1->DIER = 0x0001; // UIE(Update Interrupt Enable) Bit
        NVIC->ISER[0] = 0x02000000; // 41 Interrupt
        TIM1->CR1 |= 0x0001; // Enable CEN(Clock Enable) Bit

    // Timer 2 Configuration
        TIM2->CR1 = 0x00;
        TIM2->CR2 = 0x00;
        TIM2->PSC = (24000-1);
        TIM2->ARR = (24000-1); // 안정된 동작을 위해 1초가 아닌 좀 더 큰 시간으로 설정됨.

        TIM2->DIER = 0x0001; // UIE(Update Interrupt Enable) Bit
        NVIC->ISER[0] = 0x10000000;// 44 Interrupt
        // TIM2->CR1 |= 0x0001; // Enable CEN(Clock Enable) Bit // Don't Enable until It is out of Default

    // Timer 4 Configuration(2s)
        TIM4->CR1 = 0x00;
        TIM4->CR2 = 0x00;
        TIM4->PSC = (6000-1);
        TIM4->ARR = (6000-1);

        TIM4->DIER = 0x0001; // UIE(Update Interrupt Enable) Bit
        NVIC->ISER[0] = 0x40000000; // 46 Interrupt
        TIM4->CR1 |= 0x0001; // Enable CEN Bit


    // Key Matrix Configuartion (PB8~PB15)
        GPIOB->CRH = 0x33338888; // PB12~PB15 is Push-Pull output, PB8~PB11 is Input with Pull-Down
        GPIOB->BRR = 0x00000F00; // To make PB8~PB11 Pull-Down


    // USART Configuartion(PB6,PB7 is for USART1_TX and USART1_RX)
        USART1->BRR = 0x0EA6; // Configure Baud Rate
        USART1->CR1 = 0x0;
        USART1->CR2 = 0x0;
        USART1->CR3 = 0x0;
        USART1->CR1 |= 0x0008; // Set TE(Transmit Enable) Bit

        USART1->CR1 |= 0x2000; // Set UE(USART Enable) Bit
        // USART1->CR1 |= 0x0080; // TXEIE Bit(Don't Enable Until it is needed)
        // Interrupt Enable
        NVIC->ISER[1] |= (1<<5); // Interrupt Number 53 (16+32+5=53)
        // USART Remapping
        AFIO->MAPR |= (1<<2); // Using USART1 Remap Bit

        // PB6 Configuration
        GPIOB->CRL &= ~(0x0F000000);
        GPIOB->CRL |= 0x0B000000; // PB6, Alterante Function Output


    // Setting Variable
    key_index = 0;
    key_row = 0x01;
    a = 0;
    dot_row = 0x01;


    while(1){__WFI();} // Wait For Interrupt
} // End Main



// Define Timer Interrupt Routine 
void TIM1_UP_IRQHandler(void){
    if((TIM1->SR & 0x0001) != 0){ 
        // At First Time, Set the Row
        if (a==0){
            GPIOB->BSRR = (key_row<<12) | ((~(key_row<<28)) & 0xF0000000) ; // Using Port Bit Set/Reset Register, Setting Row(Output)   
        }
        // Move to Next Row if Timer is called 10 Times    
        if(a>=MAX_CHECKS){
            // Checking Column
            key_col = key_col & 0x0F;
            col_scan = 0x01;
            for (i=0;i<4;i++){
                if((key_col==col_scan)==1){ 
                    data[m++] = key_index; // Saving Data **Important**, Data Content is renewed every 200ms(20ms*10)                  
                    if (m==10){
                        m = 0; // Initalize
                    }
                }
                col_scan = col_scan << 1;
                key_index = key_index + 1;
            }
            key_row = key_row << 1; // To Next Row

            if (key_row == 0x10){
                key_row = 0x01; //key_row Initalization
                GPIOB->BSRR = (key_row<<12) | ((~(key_row<<28)) & 0xF0000000) ; // Using Port Bit Set/Reset Register, Setting Row(Output)   
                key_index = 0; //key_index Initalization
            }
            else
                GPIOB->BSRR = (key_row<<12) | ((~(key_row<<28)) & 0xF0000000) ; // Using Port Bit Set/Reset Register, Setting Row(Output)   
            a = 0; // Reset Parameter

            for (i = 0; i < MAX_CHECKS; i++) {
                State[i] = 0;
            } // Reset Array
        }
        ++a; // Add 'a' to check if it is called 10 times

        // Debouncing Mechanism (Updating Debounced_States with 20ms)
        u32 j;
        State[Index]=((GPIOB->IDR>>8) & 0xF); // Get B9~B11 Data and Put in State[Index] 
        ++Index;
        j = 0xFF;

        if(Index>=MAX_CHECKS){
            u32 k;
            for(k=0; k<MAX_CHECKS;k++){
                j = j & State[k];
            }
            key_col = j;
            Index = 0;
        } // Checking 10 times and update key_col

        
        // 여기서부터 나온 Data에 따른 동작 결정
        if((m==0)&(data[0]==0xFF)){} // No Data is confirmed, Do Nothing

        else if ((m==0)&(data[0]!=0xFF)){ // When the data goes to final and return to m=0
            if ((data[9] >= 0) & (data[9] <= 0xA)){
                USART1->CR1 |= 0x80; // Enable TXEIE Bit

            } // When Arabic Number or * is pressed, USART DR에 눌린 Data 전송, Remove는 USART에서 수행


            if ((data[9] == 0xB)|(Long_Press_Check_Count_On)){ // Long Press Check Timer 4가 체크하게, Data가 초기화 된 이후로도 이 조건이 만족 되게 하기 위해 Long_Press_Check_Count_On을 Or로

                Long_Press_Check_Count_On = 0x01;
                if(Long_Press_Check_Count<(How_Long_For_Press_Star-2)){ 
                    // Remove Data
                    for(i=0;i<10;i++){
                        data[i] = 0xFF;
                    }           
                }

                if(Long_Press_Check_Count>How_Long_For_Press_Star){ // 3초 뒤에 체크
                    if(data[9] == 0xB){ // 체크 했는데 그 때 0xB라면 0xB를 전송 후 Remove Data
                        Long_Press_Check_Count_On = 0x00;

                        data[9] = 0x0B;
                        USART1->CR1 |= 0x80; // Enable TXEIE Bit

                    }
                    else if(data[9] == 0xC){ // 체크 했는데 그 때 0xC라면 0xC 전송 후 Remove Data
                        Long_Press_Check_Count_On = 0x00;
                        // Remove Data
                        data[9] = 0x0C; // 0xB를 0xC로 변경
                        USART1->CR1 |= 0x80; // Enable TXEIE Bit //* 여기서 TXEIE Bit를 Enable
                    }
                    Long_Press_Check_Count_On = 0x0;
                    Long_Press_Check_Count = 0x0;
                }

            }
        }

        else {
            if ((data[m-1] >= 0) & (data[m-1] <= 0x9)){
                USART1->CR1 |= 0x80; // Enable TXEIE Bit

                // Timer 2 Initalize
                TIM2->CR1 = 0x0; // Disable Cen Bit
                TIM2->CNT = 0; // Initalize Count
                TIM2->SR &= ~(1<<0); // Initalize Flag
                TIM2->CR1 = 0x1; // Enable CEN(Clock Enable) Bit // To Check Time Over between pressing the button

            } // When Arabic Number is pressed, USART DR에 눌린 Data 전송, Remove는 USART에서 수행

            if(data[m-1] == 0xA){
                USART1->CR1 |= 0x80; // Enable TXEIE Bit

                // Timer 2 Initalize
                TIM2->CR1 = 0x0; // Disable Cen Bit
                TIM2->CNT = 0; // Initalize Count
                TIM2->SR &= ~(1<<0); // Initalize Flag            
            } // When * is pressed, USART DR에 눌린 Data 전송, Remove는 USART에서 수행


            if ((data[m-1] == 0xB)|(Long_Press_Check_Count_On)){ // Long Press Check Timer 4가 체크하게, Data가 초기화 된 이후로도 이 조건이 만족 되게 하기 위해 Long_Press_Check_Count_On을 Or로

                // Timer 2 Initalize
                TIM2->CR1 = 0x0; // Disable Cen Bit
                TIM2->CNT = 0; // Initalize Count
                TIM2->SR &= ~(1<<0); // Initalize Flag    

                //
                Long_Press_Check_Count_On = 0x01;
                if(Long_Press_Check_Count<(How_Long_For_Press_Star-2)){ 
                    // Remove Data
                    for(i=0;i<10;i++){
                        data[i] = 0xFF;
                    }           
                }

                if(Long_Press_Check_Count>How_Long_For_Press_Star){ // 3초 뒤에 체크
                    if(data[m-1] == 0xB){ // 체크 했는데 그 때 0xB라면 0xB를 전송 후 Remove Data
                        Long_Press_Check_Count_On = 0x00;
                        Debug_trans = 0x0B;
                        data[m-1] = 0x0B;
                        USART1->CR1 |= 0x80; // Enable TXEIE Bit

                    }
                    else{ // 체크 했는데 그 때 0xB가 아니라면 0xC 전송 후 Remove Data
                        Long_Press_Check_Count_On = 0x00;
                        // Remove Data
                        Debug_trans = 0x0C;
                        data[m-1] = 0x0C; // 0xB를 0xC로 변경
                        USART1->CR1 |= 0x80; // Enable TXEIE Bit //* 여기서 TXEIE Bit를 Enable
                    }
                    Long_Press_Check_Count_On = 0x0;
                    Long_Press_Check_Count = 0x0;
                }

            }

        }

        TIM1->SR &= ~(1<<0); // Don't forget to Clear UIF
    }
} // This Timer is for Key Matrix Scanning and Debouncing(T=20ms)

void TIM2_IRQHandler(void){
    if((TIM2->SR & 0x0001) != 0){

        data[m++] = 0x0D; // Send Time Out
        USART1->CR1 |= 0x80; // Enable TXEIE Bit
        TIM2->CR1 = 0x0; // Disable Cen Bit
        TIM2->SR &= ~(1<<0); // Don't forget to Clear UIF 
    }
}



void TIM4_IRQHandler(void){
    if((TIM4->SR & 0x0001) != 0){ 
        //
        if(Long_Press_Check_Count_On){
            Long_Press_Check_Count++;
        }

        TIM4->SR &= ~(1<<0); // Don't forget to Clear UIF
    }

} // This timer is to Check Long_Press

// Define USART Interrupt Routine 
void USART1_IRQHandler (void){
    if (USART1->SR & 0x80){ // Checking TXE Bit
        // Timer 2 Initalize
        TIM2->CNT = 0; // Initalize Count
        TIM2->SR &= ~(1<<0); // Initalize Flag
        //
        USART1->DR = data[m-1];
        USART1->CR1 &= ~0x80; // 하나의 Data를 보낸 후, TXEIE Bit를 OFF 한다.
        // Remove Data
        for(i=0;i<10;i++){
            data[i] = 0xFF;
        }     

    } 
} // Transport 1 Data and disable USART until other data is inserted