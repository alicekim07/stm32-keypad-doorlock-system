#include <stm32f10x.h>

#define FLASH_PAGE_START_ADDRESS 0x08008000 //medium density device page32
#define PASSWORD_LENGTH 8 

u32 KEY1 = 0x45670123;
u32 KEY2 = 0xCDEF89AB;

void Flash_Unlock(void) {
    if ((FLASH->CR & 0x80) != 0) {//lock check
        FLASH->KEYR = KEY1;
        FLASH->KEYR = KEY2;//unlock
    }
}

void Flash_Lock(void) {
    FLASH->CR |= 0x80; //lock
}

void Flash_ErasePage(uint32_t pageAddress) {
    Flash_Unlock();
    while ((FLASH->SR & 0x01) != 0); //busy check
    
    FLASH->CR |= 0x0002; // per set
    FLASH->AR = pageAddress; 
    FLASH->CR |= 0x0040; // start erase

    while ((FLASH->SR & 0x01) != 0); 

    FLASH->CR &= ~(0x00000002); // per reset
    Flash_Lock();
}

void Flash_ProgramWord(uint32_t address, uint32_t data) {
    Flash_Unlock();
    while ((FLASH->SR & 0x01) != 0);//busy check

    FLASH->CR |= 0x01; // programming mode
    *(uint16_t*)address = (uint16_t)data; // low 16bit store
    while ((FLASH->SR & 0x01) != 0);

    address += 2;
    data >>= 16;
    *(uint16_t*)address = (u16)data; // high 16bit store
    while ((FLASH->SR & 0x01) != 0);

    FLASH->CR &= ~(0x00000001); // programming mode reset
    Flash_Lock();
}

void Flash_Write(uint32_t address, uint32_t* data, uint32_t length) {

    Flash_ErasePage(address);

    for (uint32_t i = 0; i < length; i++) {
        Flash_ProgramWord(address + (i * 4), data[i]);
    }

  
}

void Flash_Read(uint32_t address, uint32_t* data, uint32_t length) {
    for (uint32_t i = 0; i < length; i++) {
        data[i] = *(uint32_t*)(address + (i * 4));
    }
}

uint32_t password[PASSWORD_LENGTH] = {0, 1, 2, 3, 4, 5, 6, 7};

void Save_Password(void) {
    Flash_Write(FLASH_PAGE_START_ADDRESS, password, PASSWORD_LENGTH);
}

void Load_Password(void) {
    Flash_Read(FLASH_PAGE_START_ADDRESS, password, PASSWORD_LENGTH);
}

int main(void) {
	RCC->CR |= 0x00000001; //rc oscillator enable




    Load_Password();

 
    int condition = 1;

    while (1) {
			
        if (condition) {
          

            Save_Password();
            condition = 0; 
        }


    }
}      