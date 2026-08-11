################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../HIMI_ECU.c \
../Timer.c \
../gpio.c \
../keypad.c \
../lcd.c \
../twi.c \
../uart.c 

OBJS += \
./HIMI_ECU.o \
./Timer.o \
./gpio.o \
./keypad.o \
./lcd.o \
./twi.o \
./uart.o 

C_DEPS += \
./HIMI_ECU.d \
./Timer.d \
./gpio.d \
./keypad.d \
./lcd.d \
./twi.d \
./uart.d 


# Each subdirectory must supply rules for building sources it contributes
%.o: ../%.c subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: AVR Compiler'
	avr-gcc -Wall -g2 -gstabs -O0 -fpack-struct -fshort-enums -ffunction-sections -fdata-sections -std=gnu99 -funsigned-char -funsigned-bitfields -mmcu=atmega32 -DF_CPU=8000000UL -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


