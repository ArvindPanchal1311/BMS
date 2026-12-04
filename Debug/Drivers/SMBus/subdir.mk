################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/SMBus/smbus.c 

OBJS += \
./Drivers/SMBus/smbus.o 

C_DEPS += \
./Drivers/SMBus/smbus.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/SMBus/%.o Drivers/SMBus/%.su Drivers/SMBus/%.cyclo: ../Drivers/SMBus/%.c Drivers/SMBus/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F302x8 -c -I../Core/Inc -I../Drivers/STM32F3xx_HAL_Driver/Inc -I../Drivers/STM32F3xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F3xx/Include -I../Drivers/CMSIS/Include -I../Application/Inc -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-SMBus

clean-Drivers-2f-SMBus:
	-$(RM) ./Drivers/SMBus/smbus.cyclo ./Drivers/SMBus/smbus.d ./Drivers/SMBus/smbus.o ./Drivers/SMBus/smbus.su

.PHONY: clean-Drivers-2f-SMBus

