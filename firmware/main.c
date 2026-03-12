// Header File
#include <stm32f10x.h>
#include <math.h>

// PreProcessor
#define ADC1_DR_BASE 0x4001244C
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
u32 Temperature[3] = {3,3,3}; // For Test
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
//
u16 ADCConverted; // This Variable gets ADC Converted Value
u32 Temp_Count;
float Temp_temp;
float Analog_Voltage;

// Font Look UP Table
u8 font8x8[21][8]={
    {0x3c,0x42,0x46,0x4a,0x52,0x62,0x3c,0x00}, //   0
    {0x10,0x30,0x50,0x10,0x10,0x10,0x7c,0x00}, //   1
    {0x3c,0x42,0x02,0x0c,0x30,0x42,0x7e,0x00}, //   2
    {0x3c,0x42,0x02,0x1c,0x02,0x42,0x3c,0x00}, //   3
    {0x08,0x18,0x28,0x48,0xfe,0x08,0x1c,0x00}, //   4
    {0x7e,0x40,0x7c,0x02,0x02,0x42,0x3c,0x00}, //   5
    {0x1c,0x20,0x40,0x7c,0x42,0x42,0x3c,0x00}, //   6
    {0x7e,0x42,0x04,0x08,0x10,0x10,0x10,0x00}, //   7
    {0x3c,0x42,0x42,0x3c,0x42,0x42,0x3c,0x00}, //   8
    {0x3c,0x42,0x42,0x3e,0x02,0x04,0x38,0x00}, //   9
    {0x18,0x24,0x42,0x42,0x7e,0x42,0x42,0x00}, //   A
    {0x7c,0x22,0x22,0x3c,0x22,0x22,0x7c,0x00}, //   B
    {0x1c,0x22,0x40,0x40,0x40,0x22,0x1c,0x00}, //   C
    {0x78,0x24,0x22,0x22,0x22,0x24,0x78,0x00}, //   D
    {0x7e,0x22,0x28,0x38,0x28,0x22,0x7e,0x00}, //   E
    {0x7e,0x22,0x28,0x38,0x28,0x20,0x70,0x00}, //   F
    {0x00,0x7e,0x08,0x08,0x08,0x08,0x08,0x00}, //   T
    {0x3c,0x42,0x81,0x81,0x81,0x42,0x3c,0x00}, //   O
    {0x81,0x42,0x24,0x18,0x18,0x24,0x42,0x81}, //   X
    {0x78,0x24,0x22,0x22,0x22,0x24,0x78,0x00}, //   D
    {0x7e,0x81,0x81,0x7e,0x80,0x80,0x80,0x00}, //   P
};


// Declare User defined Functions
void Function0 (void);
void Function1 (void); // Arabic Number is pressed on Function 1
void Function2 (void);
void Function3 (void);
void Function4 (void);
// 
void Function1_2 (void); // Arabic Number is pressed on Function 2
void Function1_3 (void); // Arabic Number is pressed on Function 3
void Function1_4 (void); // Arabic Number is pressed on Function 4
//
void Function_T (void);
void Function_O (void);
void Function_X (void);
void Function_D (void);
void Function_P (void);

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
        RCC->APB1ENR |= 0x7; // Enable Timer4,Timer3,Timer2
        RCC->AHBENR |= 0x00000001; // Enable DMA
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
        TIM2->PSC = (300-1);
        TIM2->ARR = (100-1);

        TIM2->DIER = 0x0001; // UIE(Update Interrupt Enable) Bit
        NVIC->ISER[0] = 0x10000000;// 44 Interrupt
        // TIM2->CR1 |= 0x0001; // Enable CEN(Clock Enable) Bit // Don't Enable until It is out of Default
    // Timer 3 Configuration (1s)
        TIM3->CR1 = 0x00;
        TIM3->CR2 = 0x00;
        TIM3->PSC = (6000-1);
        TIM3->ARR = (6000-1);

        TIM3->DIER = 0x0001; // UIE(Update Interrupt Enable) Bit
        NVIC->ISER[0] = 0x20000000; //45 Interrupt
        // TIM3->CR1 |= 0x0001; // Enable CEN(Clock Enable) Bit // Don't Enable until it is needed

    // Timer 4 Configuration(2s)
        TIM4->CR1 = 0x00;
        TIM4->CR2 = 0x00;
        TIM4->PSC = (6000-1);
        TIM4->ARR = (6000-1);

        TIM4->DIER = 0x0001; // UIE(Update Interrupt Enable) Bit
        NVIC->ISER[0] = 0x40000000; // 46 Interrupt
        TIM4->CR1 |= 0x0001; // Enable CEN Bit

        // Using Output Compare Mode

    // Dot Matrix Configuration ()
        GPIOA->CRL = 0x33333333; // PA4~PA12 is Push-Pull output
        GPIOA->CRH = 0x33333333; // 
        GPIOB->CRL = 0x0330; // PB1,PB2 is Push-Pull output
        GPIOC->CRL = 0x33333333; //PC0~PC7 is Push-Pull Output
        GPIOC->CRH = 0x00033333; //PC8~PC12 is Push-Pull Output

    // Key Matrix Configuartion (PB8~PB15)
        GPIOB->CRH = 0x33338888; // PB12~PB15 is Push-Pull output, PB8~PB11 is Input with Pull-Down
        GPIOB->BRR = 0x00000F00; // To make PB8~PB11 Pull-Down

    // 

    // Configure DMA1 Channel 1(For ADC)
        DMA1_Channel1->CCR = 0x00003520; // PL, MSIZE, PSIZE, Circular
        DMA1_Channel1->CNDTR = 1; // Data to Transmit through DMA 
        DMA1_Channel1->CPAR = ADC1_DR_BASE; // Addresss of ADC1
        DMA1_Channel1->CMAR = (u32)&ADCConverted; // Address of Temperature


        // ADC Configuration(PB0 is for ADC Pin)
        GPIOB->CRL &= 0xFFFFFFF0; // PB0 Configuration(Analog Input)
        //
        ADC1->CR1 = 0x00000000;
        ADC1->CR2 = 0x001E0102; // EXTTRIG,EXTSEL(Software),DMA(ADC EOC Bit On, then DMA Enable), CONT
        ADC1->SMPR2 = 0x07000000; // Channel 8
        ADC1->SQR1 = 0x00000000;
        ADC1->SQR2 = 0x00000000;
        ADC1->SQR3 = 0x00000008; // Channel 8 First

        //
        DMA1_Channel1->CCR |= 0x00000001; // DMA Enable
        ADC1->CR2 |= 0x00000001; // ADON Set
        ADC1->CR2 |= 0x00400000; // SWS STart


    // USART Configuartion(PB6,PB7 is for USART1_TX and USART1_RX)


    // Setting Variable
    key_index = 0;
    key_row = 0x01;
    a = 0;
    dot_row = 0x01;

    // Call Default Mode
    Function0();

    ////////////////Function/////////////////// Function들에서는 Timer 설정을 바꾼다.
    while(1){
        // Function 0 (Default)
        if (Function_flag[0]){
            // Timer 2 Disable
            TIM2->DIER = 0x0000;
            TIM2->CR1 = 0x0000;
            
            // Allow Timer1 Interrupt
            TIM1->DIER = 0x0001;
            TIM1->CR1 |= 0x0001; // UIE Bit ON
            // Timer 3 Initalize, Enable
            TIM3->CNT = 0; // Initalize Count
            TIM3->SR &= ~(1<<0); // Initalize Flag
            TIM3->CR1 |= 0x0001; // Enable CEN(Clock Enable) Bit


            //
            for (i = 0; i < 13; i++) {
                Call_by_Function[i] = 0;
            } // Reset Array
            Call_by_Function[0] = 1; // To ensure timer3 that it is called by Function0
            
            // Remove Data
            if (m==0){
                data[9] = 0xFF;
            }
            else{
                data[m-1] = 0xFF; 
            }

            //
            Function_flag[0] = 0; // Reset
        }

        // Function1 (When Arabic Number is pressed from Default State(Function 0))
        if (Function_flag[1]){
            // Disalbe Timer1 Interrupt(Don't allow Number press)
            TIM1->DIER = 0x0000; // UIE Bit OFF
            // Timer 3 Initalize
            TIM3->CNT = 0; // Initalize Count
            TIM3->SR &= ~(1<<0); // Initalize Flag
            TIM3->CR1 = 0x0; // Disable CEN(Clock Enable) Bit
            // Timer 2 Enable
            TIM2->CR1 |= 0x01;
            TIM2->DIER = 0x0001;
            // Reset Call_by_function
            for (i = 0; i < 13; i++) {
                Call_by_Function[i] = 0;
            } 
            Call_by_Function[1] = 1; // To ensure timer3 that it is called by Function1
            // Show Time and Temperature
            Number_of_Data = 0x9;
            if(Is_Time_Setted){
                for(i=0;i<6;i++){
                    Data_to_Show[i] = Time[i];                
                }
            }
            else{
                for(i=0;i<6;i++){
                    Data_to_Show[i] = Inital_Time[i];
                }
            }

            for(i=0;i<3;i++){
                Data_to_Show[i+6] = Temperature[i];
            }
            // Remove Data
            if (m==0){
                data[9] = 0xFF;
            }
            else{
                data[m-1] = 0xFF;
            } // If it is no removed, Function 1 is repeated

            // Reset
            Function_flag[1] = 0; // Reset Flag
        }

        // Function2 (When * is pressed)
        if (Function_flag[2]){
            // Timer 3 Initalize
            TIM3->CNT = 0; // Initalize Count
            TIM3->SR &= ~(1<<0); // Initalize Flag
            TIM3->CR1 = 0x0; // Disable CEN(Clock Enable) Bit
            // Timer 2 Enable (Dot matirx Enable)
            TIM2->CR1 |= 0x01;
            TIM2->DIER = 0x0001;
            // Reset Call_by_function
            for (i = 0; i < 13; i++) {
                Call_by_Function[i] = 0;
            } // Reset Array           
            Call_by_Function[2] = 1; // To ensure timer3 that it is called by Function2
            // Remove Data
            if (m==0){
                data[9] = 0xFF;
            }
            else{
                data[m-1] = 0xFF; 
            }

            // Reset
            Function_flag[2] = 0; // Reset
        }
        
        // Function3 (When # is pressed)
        if (Function_flag[3]){
            // Timer 3 Initalize
            TIM3->CNT = 0; // Initalize Count
            TIM3->SR &= ~(1<<0); // Initalize Flag
            TIM3->CR1 = 0x0; // Disable CEN(Clock Enable) Bit
            // Timer 2 Enable
            TIM2->CR1 |= 0x01;
            TIM2->DIER = 0x0001;
            // Reset Call_by_function
            for (i = 0; i < 13; i++) {
                Call_by_Function[i] = 0;
            } // Reset Array
            Call_by_Function[3] = 1; // To ensure timer3 that it is called by Function3
            // Remove Data
            if (m==0){
                data[9] = 0xFF;
            }
            else{
                data[m-1] = 0xFF; 
            }
            g=0;
            // Reset
            Function_flag[3] = 0; // Reset
        } 

        // Function 4 (When # is longly pressed)
        if (Function_flag[4]){
            // Timer 3 Initalize
            TIM3->CR1 = 0x0; // Disable CEN Bit
            TIM3->CNT = 0; // Initalize Count
            TIM3->SR &= ~(1<<0); // Initalize Flag
            TIM3->CR1 = 0x1; // Disable CEN(Clock Enable) Bit
            // Timer 2 Enable
            TIM2->CR1 |= 0x01;
            TIM2->DIER = 0x0001;
            // Reset Call_by_function
            for (i = 0; i < 13; i++) {
                Call_by_Function[i] = 0;
            } // Reset Array
            Call_by_Function[4] = 1; // To ensure timer3 that it is called by Function4

            g=0;
            //
            Function_flag[4] = 0; // Reset
        }

        // Function 1_2 (When Arabic Number is pressed from Function2)
        if (Function_flag[5]){
            // Timer 3 Initalize
            TIM3->CR1 = 0x0; // Disable Cen Bit
            TIM3->CNT = 0; // Initalize Count
            TIM3->SR &= ~(1<<0); // Initalize Flag
            TIM3->CR1 = Time_Over; // Enable CEN(Clock Enable) Bit // To Check Time Over between pressing the button //**********Test it should be 1 to Check Time out*/
            // Timer 2 is already Enabled from Function2, Timer 1 is don't need to be disabled
            // Reset Call_by_function
            for (i = 0; i < 13; i++) {
                Call_by_Function[i] = 0;
            } // Reset Array
            Call_by_Function[5] = 1; // To ensure timer3 that it is called by Function1_2
            // Show Pressed Data
            Data_to_Show[Number_of_Data] = data[m-1];
            Number_of_Data++;
            // Store Data
            if(z<5){
                Time[z] = data[m-1];
                z++;
            }
            else{
                Time[z] = data[m-1];
                Is_Time_Setted = 0x01;
                z = 0; // z++;
            } 
            // Remove Data
            if (m==0){
                data[9] = 0xFF;
            }
            else{
                data[m-1] = 0xFF; 
            }

            //
            Function_flag[5] = 0; // Flag Reset
        }
        // Function 1_3 (When Arabic Number is pressed from Function3)
        if (Function_flag[6]){
            TIM3->CR1 = 0x0; // Disable Cen Bit
            TIM3->CNT = 0; // Initalize Count
            TIM3->SR &= ~(1<<0); // Initalize Flag
            TIM3->CR1 = Time_Over; // Enable CEN(Clock Enable) Bit // To Check Time Over between pressing the button //**********Test it should be 1 to Check Time out*/
            for (i = 0; i < 13; i++) {
                Call_by_Function[i] = 0;
            } // Reset Array
            Call_by_Function[6] = 1; // To ensure timer3 that it is called by Function1_3
            // Show Pressed Data
            Data_to_Show[Number_of_Data] = data[m-1];
            Number_of_Data++;
            // Store Data
            if(t<7){
                Password_Check[t] = data[m-1];
                t++;
            }
            else{
                Password_Check[t] = data[m-1];
                t = 0; 
            } 
            // Remove Data
            if (m==0){
                data[9] = 0xFF;
            }
            else{
                data[m-1] = 0xFF; 
            }
            //
            Function_flag[6] = 0; // Reset

        }
        // Function 1_4 (When Arabic Number is pressed from Function4)
        if (Function_flag[7]){
            TIM3->CR1 = 0x0; // Disable Cen Bit
            TIM3->CNT = 0; // Initalize Count
            TIM3->SR &= ~(1<<0); // Initalize Flag
            TIM3->CR1 = Time_Over; // Enable CEN(Clock Enable) Bit // To Check Time Over between pressing the button //**********Test it should be 1 to Check Time out*/
            for (i = 0; i < 13; i++) {
                Call_by_Function[i] = 0;
            } // Reset Array
            Call_by_Function[7] = 1; // To ensure timer3 that it is called by Function1_4
            // Show Pressed Data
            Data_to_Show[Number_of_Data] = data[m-1];
            Number_of_Data++;
            // Store Data
            if(g<7){
                Password[g] = data[m-1];
                g++;
            }
            else{
                Password[g] = data[m-1];
                g = 0; 
            } 
            // Remove Data
            if (m==0){
                data[9] = 0xFF;
            }
            else{
                data[m-1] = 0xFF; 
            }
            //
            Function_flag[7] = 0; // Reset
        }
        
        // Function_T
        if (Function_flag[8]){
            // Timer 3 Initalize
            TIM3->CR1 = 0x0; // Disable Cen Bit
            TIM3->CNT = 0; // Initalize Count
            TIM3->SR &= ~(1<<0); // Initalize Flag
            TIM3->CR1 = 0x1; // Enable CEN(Clock Enable) Bit // To Check Time Over between pressing the button
            for (i = 0; i < 13; i++) {
                Call_by_Function[i] = 0;
            } // Reset Array
            Call_by_Function[8] = 1; // To ensure timer3 that it is called by Function_T

            //
            Function_flag[8] = 0; // Reset
        }
        // Function_O
        if (Function_flag[9]){
            // Data to show
            Number_of_Data = 0x01;
            Data_to_Show[0] = 0x11;
            // Timer 3 Initalize
            TIM3->CR1 = 0x0; // Disable Cen Bit
            TIM3->CNT = 0; // Initalize Count
            TIM3->SR &= ~(1<<0); // Initalize Flag
            TIM3->CR1 = 0x1; // Enable CEN(Clock Enable) Bit // To Check Time Over between pressing the button
            for (i = 0; i < 13; i++) {
                Call_by_Function[i] = 0;
            } // Reset Array
            Call_by_Function[9] = 1; // To ensure timer3 that it is called by Function_O
            // Remove Data
            for(i=0;i<10;i++){
                data[i] = 0xFF;
            }
            // Reset Password_Check
            for(i=0;i<8;i++){
                Password_Check[i] = 0x0;
            }
            t=0;
            //
            Function_flag[9] = 0; // Reset
        }
        // Function_X
        if (Function_flag[10]){
            // Data to show
            Number_of_Data = 0x01;
            Data_to_Show[0] = 0x12;
            // Timer 3 Initalize
            TIM3->CR1 = 0x0; // Disable Cen Bit
            TIM3->CNT = 0; // Initalize Count
            TIM3->SR &= ~(1<<0); // Initalize Flag
            TIM3->CR1 = 0x1; // Enable CEN(Clock Enable) Bit // To Check Time Over between pressing the button
            for (i = 0; i < 13; i++) {
                Call_by_Function[i] = 0;
            } // Reset Array
            Call_by_Function[10] = 1; // To ensure timer3 that it is called by Function_X
            // Remove Data
            for(i=0;i<10;i++){
                data[i] = 0xFF;
            }
            // Reset Password_Check
            for(i=0;i<8;i++){
                Password_Check[i] = 0x0;
            }
            t=0;
            //
            Function_flag[10] = 0; // Reset
        }
        // Function_D
        if (Function_flag[11]){
            // Data to show
            Number_of_Data = 0x01;
            Data_to_Show[0] = 0x13;
            // Timer 3 Initalize
            TIM3->CR1 = 0x0; // Disable Cen Bit
            TIM3->CNT = 0; // Initalize Count
            TIM3->SR &= ~(1<<0); // Initalize Flag
            TIM3->CR1 = 0x1; // Enable CEN(Clock Enable) Bit // To Check Time Over between pressing the button
            for (i = 0; i < 13; i++) {
                Call_by_Function[i] = 0;
            } // Reset Array
            Call_by_Function[11] = 1; // To ensure timer3 that it is called by Function_D
            // Remove Data
            for(i=0;i<10;i++){
                data[i] = 0xFF;
            } // If it is no removed, Function D is repeated
            // Reset Password_Check
            for(i=0;i<8;i++){
                Password_Check[i] = 0x0;
            }
            t=0;
            //
            Password_Lock = 0x01;
            //
            Function_flag[11] = 0; // Reset
        }
        // Function_P 
        if (Function_flag[12]){
            // Data to show
            Number_of_Data = 0x01;
            Data_to_Show[0] = 0x14;
            // Timer 3 Initalize
            TIM3->CR1 = 0x0; // Disable Cen Bit
            TIM3->CNT = 0; // Initalize Count
            TIM3->SR &= ~(1<<0); // Initalize Flag
            TIM3->CR1 = 0x1; // Enable CEN(Clock Enable) Bit // To Check Time Over between pressing the button
            // Timer 2 Enable
            TIM2->CR1 |= 0x01;
            TIM2->DIER = 0x0001;

            for (i = 0; i < 13; i++) {
                Call_by_Function[i] = 0;
            } // Reset Array
            Call_by_Function[12] = 1; // To ensure timer3 that it is called by Function_P
            // Remove Data
            for(i=0;i<10;i++){
                data[i] = 0xFF;
            }

            //
            Function_flag[12] = 0; // Reset
        }

    }

} // End Main



// Define Timer Interrupt Routine // Timer에서 Call_by_Function을 통해 결과 제어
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
                            /* 여기서 부터 수정. 길게 누르는 걸 어떻게 처리할 것인지.*/

        
        //
        if((m==0)&(data[0]==0xFF)){} // No Data is confirmed, Do Nothing

        /* 여기 else if 문쪽 수정 필요함 */ //문제는 없는데 확인 필요함

        // else if ((m==0)&(data[0]!=0xFF)){ // When the data goes to final and return to m=0
        //     if (data[9] >= 0 && data[9] <= 9){
        //         if(Call_by_Function[0]==1){
        //             Function1();
        //         }
        //         else if((Call_by_Function[2]==1)|(Call_by_Function[5]==1)){
        //             Function1_2();
        //         }
        //         else if((Call_by_Function[3]==1)|(Call_by_Function[6]==1)){
        //             Function1_3();
        //         }
        //         else if((Call_by_Function[4]==1)|(Call_by_Function[7]==1)){
        //             Function1_4();
        //         }
        //     } // When Arabic Number is pressed

        //     if (data[9] == 0xA){
        //         if(Call_by_Function[0]==1){
        //             Function2();
        //         }
        //         else if(Call_by_Function[5]==1){
        //             GPIOC->BSRR = 0xFF; // Turn Off Until Other will use
        //             Number_of_Data = 0x0;
        //             Data_to_Show[0] = 0x0;
        //             Data_to_Show[1] = 0x0;
        //             Function0();
        //         } // *->* Again(Go Back to Default)
        //     } // When * is pressed

        //     if (data[9] == 0xB){
        //         if(Call_by_Function[0]==1){
        //             Function3();
        //         }
        //         else if(Call_by_Function[6]==1){
        //             Number_of_Data = 0x0;
        //             if(Password_True==1){
        //                 Function_O();
        //             }
        //             else{
        //                 if(Password_False_Times<2){
        //                     Function_X();
        //                 }
        //                 else{
        //                     Function_D();
        //                 }
        //             }
        //         } // #-># Again
        //     } // When # is pressed

        //     if (Long_Press == 0xB){ 
        //         Function4();
        //     }// When # is longly pressed
        // }
        else { // 여길 변경할 때는 두개 모두 변경(위쪽 else if 쪽도)
            if ((data[m-1] >= 0) & (data[m-1] <= 9)){
                if(Call_by_Function[0]==1){
                    Function1();
                }
                else if((Call_by_Function[2]==1)|(Call_by_Function[5]==1)){
                    Function1_2();
                }
                else if((Call_by_Function[3]==1)|(Call_by_Function[6]==1)){
                    Function1_3();
                }
                else if((Call_by_Function[4]==1)|(Call_by_Function[7]==1)){
                    Function1_4();
                }
            } // When Arabic Number is pressed 

            if (data[m-1] == 0xA){
                if(Call_by_Function[0]==1){
                    Function2();
                }
                else if(Call_by_Function[5]==1){
                    GPIOC->BSRR = 0xFF; // Turn Off Until Other will use
                    Number_of_Data = 0x0;
                    Data_to_Show[0] = 0x0;
                    Data_to_Show[1] = 0x0;
                    Function0();
                } // Go Back to Default
            } // When * is pressed

            if ((data[m-1] == 0xB)|(Long_Press_Check_Count_On)){ // Long Press Check Timer 4가 체크하게, Data가 초기화 된 이후로도 이 조건이 만족 되게 하기 위해 Long_Press_Check_Count_On을 Or로

                Long_Press_Check_Count_On = 0x01;
                if(Long_Press_Check_Count<(How_Long_For_Press_Star-2)){ // 여기 수정됨
                    // Remove Data
                    for(i=0;i<10;i++){
                        data[i] = 0xFF;
                    }           
                }

                if(Long_Press_Check_Count>How_Long_For_Press_Star){ // 3초 뒤에 체크
                    if(data[m-1] != 0xB){ // 체크 했는데 그 때 0xB가 아니라면 Function 3 수행
                        Long_Press_Check_Count_On = 0x00;
                        // Remove Data
                        for(i=0;i<10;i++){
                            data[i] = 0xFF;
                        }     
                        if(Password_Lock){} // Do Nothing

                        else{
                            if(Call_by_Function[0]==1){
                                Function3();
                            }
                            else if(Call_by_Function[6]==1){
                                Number_of_Data = 0x0;
                                Password_True = 0x01;
                                for(i=0;i<8;i++){
                                    if(Password[i]==Password_Check[i]){
                                        Password_True = (Password_True & 0x01);
                                    }
                                    else{
                                        Password_True = 0x0;
                                    }
                                }

                                if(Password_True==1){
                                    Function_O();
                                }
                                else{
                                    if(Password_False_Times<2){
                                        Function_X();
                                    }
                                    else{
                                        Function_D();
                                    } 
                                }
                            } // #-># Again
                            else if(Call_by_Function[7]==1){
                                Number_of_Data = 0x0;
                                Password_True = 0x01;                                     
                                Function0();                                
                            }
                        } // When # is pressed 
                    }
                    else{ // 체크 했는데 그 때도 0xB라면 Function 4 수행
                        Long_Press_Check_Count_On = 0x00;
                        // Remove Data
                        for(i=0;i<10;i++){
                            data[i] = 0xFF;
                        }     

                        if(Password_Lock){} // Do Nothing
                        else{
                            if(Call_by_Function[0]==1){
                                Function_P();
                            }
                            else if(Call_by_Function[6]==1){
                                Number_of_Data = 0x0;
                                Password_True = 0x01;
                                for(i=0;i<8;i++){
                                    if(Password[i]==Password_Check[i]){
                                        Password_True = (Password_True & 0x01);
                                    }
                                    else{
                                        Password_True = 0x0;
                                    }
                                }

                                if(Password_True==1){
                                    Function_O();
                                }
                                else{
                                    if(Password_False_Times<2){
                                        Function_X();
                                    }
                                    else{
                                        Function_D();
                                    }
                                }                                
                            }
                            else if(Call_by_Function[7]==1){
                                Number_of_Data = 0x0;
                                Password_True = 0x01;                                     
                                Function0();
                            }
                        }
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
        // Code for Blink
        if(Call_by_Function[1]==1){
            if(Is_Time_Setted==1){
                GPIOC->BSRR = ((~(dot_row)&0xFF)|(dot_row<<16));
                dot_row = dot_row<<1;            
            } // Time is Setted
            else{
                if((Count_Setted>=500)&&(Count_Setted)<1000){
                    GPIOC->BSRR = (0xFF);
                    dot_row = dot_row<<1;
                    Count_Setted++;
                }
                else if(Count_Setted==1000){
                    Count_Setted = 0x0;
                    dot_row = dot_row<<1;
                }
                else{
                    GPIOC->BSRR = ((~(dot_row)&0xFF)|(dot_row<<16));
                    dot_row = dot_row<<1;  
                    Count_Setted++; 
                }
            } // Time is Not Setted
        }
        else{
            GPIOC->BSRR = ((~(dot_row)&0xFF)|(dot_row<<16));
            dot_row = dot_row<<1; 
        }
        //
        if(Number_of_Data>=3){
            if(Count<500){
                Count++;
            }
            else{
                Count_Scroll_How_Many++;
                Count = 0;
            }
            //
            if(Count_Scroll_How_Many==0){
                dot_col2 = font8x8[Data_to_Show[0]][u3];
                dot_col1 = font8x8[Data_to_Show[1]][u3];
            }

            else if((0<Count_Scroll_How_Many)&&(Count_Scroll_How_Many<8)){
                dot_col_Temp = (font8x8[Data_to_Show[0]][u3]<<8)|(font8x8[Data_to_Show[1]][u3]);
                dot_col_Temp = ((dot_col_Temp>>(8-Count_Scroll_How_Many))&0xFF);
                dot_col2 = dot_col_Temp; //// Combine Data_to_Show[0] and Data_to_Show[1]

                dot_col_Temp = (font8x8[Data_to_Show[1]][u3]<<8)|(font8x8[Data_to_Show[2]][u3]);
                dot_col_Temp = ((dot_col_Temp>>(8-Count_Scroll_How_Many))&0xFF);                
                dot_col1 = dot_col_Temp; // Combine Data_to_Show[1] and Data_to_Show[2] // Need to be Added, Using Or and Masking

            }
            else{
                for (i = 0; i < 9; i++) {
                Data_to_Show[i] = Data_to_Show[i + 1];
                } // Data를 모두 왼쪽으로 민다.
                Number_of_Data--; // After Scroll, decrease Number_of_data
                Count_Scroll_How_Many = 0;
            } // Count_Scroll_How_Many = 8, Go Back to Count_Scroll_How_Many == 0

            //
            GPIOC->BSRR =  ((dot_col2&0xF8)<<5);// PC12~PC8 Set
            GPIOC->BSRR =  ((~((dot_col2&0xF8)>>3)&0x1F)<<24);// PC12~PC8 Reset
            GPIOA->BSRR = ((dot_col2&0x07)<<10)|((dot_col1&0xFC)<<2); // PA4~PA12 Set
            GPIOA->BSRR = (((~(((dot_col2&0x07)<<10)|((dot_col1&0xFC)<<2))) & 0x1FF0)<<16); // PA4~PA12 Reset  
            GPIOB->BSRR =  ((dot_col1&0x03)<<1); // PB1~PB2 Set
            GPIOB->BSRR = (((~((dot_col1&0x03)<<1))&0x06)<<16); // PB1~PB2 Reset
            
            u3++;            

            if(dot_row == 0x100){dot_row=1;u3=0;}
        } // Show it with Scroll 
        else if(Number_of_Data==2){
            dot_col2 = font8x8[Data_to_Show[0]][u2];
            dot_col1 = font8x8[Data_to_Show[1]][u2];
            GPIOC->BSRR =  ((dot_col2&0xF8)<<5);// PC12~PC8 Set
            GPIOC->BSRR =  ((~((dot_col2&0xF8)>>3)&0x1F)<<24);// PC12~PC8 Reset
            GPIOA->BSRR = ((dot_col2&0x07)<<10)|((dot_col1&0xFC)<<2); // PA4~PA12 Set
            GPIOA->BSRR = (((~(((dot_col2&0x07)<<10)|((dot_col1&0xFC)<<2))) & 0x1FF0)<<16); // PA4~PA12 Reset  
            GPIOB->BSRR =  ((dot_col1&0x03)<<1); // PB1~PB2 Set
            GPIOB->BSRR = (((~((dot_col1&0x03)<<1))&0x06)<<16); // PB1~PB2 Reset
            
            u2++;

            if(Call_by_Function[1]==1){
                Function0(); // Return to Default
                GPIOC->BSRR = 0xFF; // Turn Off Until Other will use
                Number_of_Data = 0x0;
                Data_to_Show[0] = 0x0;
                Data_to_Show[1] = 0x0;

            }

            if(dot_row == 0x100){dot_row=1;u2=0;}


        } // Show two Data

        else if(Number_of_Data==1){
            dot_col2 = font8x8[Data_to_Show[0]][u1];
            dot_col1 = 0x00;
            GPIOC->BSRR =  ((dot_col2&0xF8)<<5);// PC12~PC8 Set
            GPIOC->BSRR =  ((~((dot_col2&0xF8)>>3)&0x1F)<<24);// PC12~PC8 Reset
            GPIOA->BSRR = ((dot_col2&0x07)<<10)|((dot_col1&0xFC)<<2); // PA4~PA12 Set
            GPIOA->BSRR = (((~(((dot_col2&0x07)<<10)|((dot_col1&0xFC)<<2))) & 0x1FF0)<<16); // PA4~PA12 Reset  
            GPIOB->BSRR =  ((dot_col1&0x03)<<1); // PB1~PB2 Set
            GPIOB->BSRR = (((~((dot_col1&0x03)<<1))&0x06)<<16); // PB1~PB2 Reset
            
            u1++;




            if(dot_row == 0x100){dot_row=1;u1=0;}
        } // Show one Data
        else{
            dot_col2 = 0x00;
            dot_col1 = 0x00;
            GPIOC->BSRR =  ((dot_col2&0xF8)<<5);// PC12~PC8 Set
            GPIOC->BSRR =  ((~((dot_col2&0xF8)>>3)&0x1F)<<24);// PC12~PC8 Reset
            GPIOA->BSRR = ((dot_col2&0x07)<<10)|((dot_col1&0xFC)<<2); // PA4~PA12 Set
            GPIOA->BSRR = (((~(((dot_col2&0x07)<<10)|((dot_col1&0xFC)<<2))) & 0x1FF0)<<16); // PA4~PA12 Reset  
            GPIOB->BSRR =  ((dot_col1&0x03)<<1); // PB1~PB2 Set
            GPIOB->BSRR = (((~((dot_col1&0x03)<<1))&0x06)<<16); // PB1~PB2 Reset
            if(dot_row == 0x100){dot_row=1;}
        } // Nothing to Show




        TIM2->SR &= ~(1<<0); // Don't forget to Clear UIF
    }

} // This timer is for Dot Matrix
void TIM3_IRQHandler(void){
    if((TIM3->SR & 0x0001) != 0){ 
        if(Call_by_Function[0] == 1){
            dot_row_default = 0xFE; // Only PC0 is Low
            dot_col_default = 0x0002; // Only PB1 is High

            GPIOC->BSRR = ((dot_row_default)|(0x01<<16)); // Set 0x08FE
            GPIOC->BSRR = (0x1F<<24); // Reset PC8~PC12
            GPIOA->BSRR = (0x1FF<<20); // Reset PA4~PA12
            GPIOB->BSRR = (0x1<<18); // Reset PB2

            if((GPIOB->ODR&0x02)){
                GPIOB->BSRR = (dot_col_default<<16);
            } //  If it is turned on, turn off
            else{
                GPIOB->BSRR = dot_col_default;
            } // If it is turned off, turn on
        } // It is called because of Function_0(Default)

        if((Call_by_Function[5] == 1)|(Call_by_Function[6] == 1)|(Call_by_Function[7]) == 1){
            Data_to_Show[0] = 0x10; // T
            Data_to_Show[1] = 0;
            Number_of_Data = 1;
            if(Call_by_Function[5]==1){
                // Reset Time
                for(i=0;i<6;i++){
                    Time[i] = 0;
                } 
            z = 0; 
            Is_Time_Setted = 0;
            }
            if(Call_by_Function[6]==1){
                // Reset Password_Check
                for(i=0;i<8;i++){
                    Password_Check[i] = 0;
                }
            // 여기 추가(Password_Check 관련 Parameter Reset)
            t = 0;
            }
            if(Call_by_Function[7]==1){
                // Reset Password
                for(i=0;i<8;i++){
                    Password[i] = 0;
                }
                // Password 관련 Paramter Reset 추가
                g = 0;
            }


            // Call Function_T
            Function_T(); // Time Out
        } // It is called because of Function5,6,7 Time Over


        // *** # 길게 수정 **///
        if(Call_by_Function[8]==1){
            Function0(); // Return to Default
            GPIOC->BSRR = 0xFF; // Turn Off Until Other will use
            Number_of_Data = 0x0;
            Data_to_Show[0] = 0x0;
            Data_to_Show[1] = 0x0;

        } 
        // ** 수정 **///

        if(Call_by_Function[9]==1){
            Function0(); // Return to Default
            GPIOC->BSRR = 0xFF; // Turn Off Until Other will use
            Number_of_Data = 0x0;
            Data_to_Show[0] = 0x0;
            Data_to_Show[1] = 0x0;
            Password_False_Times = 0;

        } // Show O for 1 second

        if(Call_by_Function[10]==1){
            Function0(); // Return to Default
            GPIOC->BSRR = 0xFF; // Turn Off Until Other will use
            Number_of_Data = 0x0;
            Data_to_Show[0] = 0x0;
            Data_to_Show[1] = 0x0;
            Password_False_Times++;

        } // Show X for 1 Second
        if(Call_by_Function[11]==1){
            Function0(); // Return to Default
            GPIOC->BSRR = 0xFF; // Turn Off Until Other will use
            Number_of_Data = 0x0;
            Data_to_Show[0] = 0x0;
            Data_to_Show[1] = 0x0;

        } // Show D for 1 second
        if(Call_by_Function[12]==1){
            Function4(); // Go to Function 4
            GPIOC->BSRR = 0xFF; // Turn Off Until Other will use
            Number_of_Data = 0x0;
            Data_to_Show[0] = 0x0;
            Data_to_Show[1] = 0x0;

        } // Show P for 1 second


        TIM3->SR &= ~(1<<0); // Don't forget to Clear UIF
    }
} // This timer is for Checking 1 sec for Many Situations.

void TIM4_IRQHandler(void){
    if((TIM4->SR & 0x0001) != 0){ 
        if(Is_Time_Setted==1){
            Time[5]++;
        }
        if(Time[5]==0xA){
            Time[4]++;
            Time[5]=0;
        }
        if(Time[4]==0x6){
            Time[3]++;
            Time[4]=0;
        }
        if(Time[3]==0xA){
            Time[2]++;
            Time[3]=0;
        }
        if(Time[2]==0x6){
            Time[1]++;
            Time[2]=0;
        }
        if(Time[1]==0xA){
            Time[0]++;
            Time[1]=0;
        }
        if((Time[0]==0x2)&(Time[1]==0x4)){
            Time[0]=0;
            Time[1]=0;
        }
        // ADC에 관련된 것도 추가되어야 함.
        Analog_Voltage = ADCConverted; // 임시 저장
        if(Temp_Count == 1){
            ADC1->CR2 |= 0x00000001; // ADON Bit Set
            Temp_Count = 0;
        }
        else{
            ADC1->CR2 |= 0x00000001; // ADON Bit Set

            while(!(ADC1->SR & 0x02)); // Wait Until EOC

            Temp_temp = Analog_Voltage*3.3/4096.0*100.0;

            for(i=0;i<3;i++){
                float divisor = pow(10.0,1.0 - (float)i);

                Temperature[i] = Temp_temp / divisor;
                Temp_temp = fmod(Temp_temp,divisor);
            }

            ADC1->CR2 &= (ADC1->CR2 & 0xFFFFFFFE); // ADON Bit Resetd
            Temp_Count++;
        }

        //
        if(Long_Press_Check_Count_On){
            Long_Press_Check_Count++;
        }

        TIM4->SR &= ~(1<<0); // Don't forget to Clear UIF
    }



} // This timer is for Time Update(1s) and Sampling Thermometer(2s). T = 2s and Update Timer(1s) with Capture/Compare



// Define User-defined Function
void Function0(void){
    for (i = 0; i < 13; i++) {
        Function_flag[i] = 0;
    } // Reset Array
    Function_flag[0] = 1;
    return;
} // Default
void Function1(void){
    for (i = 0; i < 13; i++) {
        Function_flag[i] = 0;
    } // Reset Array    
    Function_flag[1] = 1;
    return;
} // When Arabic Number is pressed
void Function2(void){
    for (i = 0; i < 13; i++) {
        Function_flag[i] = 0;
    } // Reset Array    
    Function_flag[2] = 1;
    return;
} // When * is pressed(0xA)
void Function3(void){
    for (i = 0; i < 13; i++) {
        Function_flag[i] = 0;
    } // Reset Array    
    Function_flag[3] = 1;
    return;
} // When # is pressed(0xB)
void Function4(void){
    for (i = 0; i < 13; i++) {
        Function_flag[i] = 0;
    } // Reset Array    
    Function_flag[4] = 1;
    return;
} // When # is longly pressed
void Function1_2(void){
    for (i = 0; i < 13; i++) {
        Function_flag[i] = 0;
    } // Reset Array    
    Function_flag[5] = 1;
    return;
}
void Function1_3(void){
    for (i = 0; i < 13; i++) {
        Function_flag[i] = 0;
    } // Reset Array    
    Function_flag[6] = 1;
    return;
}
void Function1_4(void){
    for (i = 0; i < 13; i++) {
        Function_flag[i] = 0;
    } // Reset Array    
    Function_flag[7] = 1;
    return;
}
void Function_T(void){
    for (i = 0; i < 13; i++) {
        Function_flag[i] = 0;
    } // Reset Array    
    Function_flag[8] = 1;
    return;    
}
void Function_O(void){
    for (i = 0; i < 13; i++) {
        Function_flag[i] = 0;
    } // Reset Array    
    Function_flag[9] = 1;
    return;    
}
void Function_X(void){
    for (i = 0; i < 13; i++) {
        Function_flag[i] = 0;
    } // Reset Array    
    Function_flag[10] = 1;
    return;    
}
void Function_D(void){
    for (i = 0; i < 13; i++) {
        Function_flag[i] = 0;
    } // Reset Array    
    Function_flag[11] = 1;
    return;    
}
void Function_P(void){
    for (i = 0; i < 13; i++) {
        Function_flag[i] = 0;
    } // Reset Array    
    Function_flag[12] = 1;
    return;    
}