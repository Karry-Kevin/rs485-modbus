################################################################################
# MRS Version: 1.9.2
# 自动生成的文件。不要编辑！
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../User/CRC_16_Check.c \
../User/Component.c \
../User/I_WDG.c \
../User/Timer_2_Interrupt.c \
../User/disp.c \
../User/key.c \
../User/main.c \
../User/mb.c \
../User/rf.c \
../User/task.c \
../User/timing.c \
../User/tm1721_app.c \
../User/util.c 

OBJS += \
./User/CRC_16_Check.o \
./User/Component.o \
./User/I_WDG.o \
./User/Timer_2_Interrupt.o \
./User/disp.o \
./User/key.o \
./User/main.o \
./User/mb.o \
./User/rf.o \
./User/task.o \
./User/timing.o \
./User/tm1721_app.o \
./User/util.o 

C_DEPS += \
./User/CRC_16_Check.d \
./User/Component.d \
./User/I_WDG.d \
./User/Timer_2_Interrupt.d \
./User/disp.d \
./User/key.d \
./User/main.d \
./User/mb.d \
./User/rf.d \
./User/task.d \
./User/timing.d \
./User/tm1721_app.d \
./User/util.d 


# Each subdirectory must supply rules for building sources it contributes
User/%.o: ../User/%.c
	@	@	riscv-none-embed-gcc -march=rv32imac -mabi=ilp32 -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized  -g -DDEBUG=1 -DCH592 -I"C:\MRS_DATA\workspace\ble_template\StdPeriphDriver\inc" -I"C:\MRS_DATA\workspace\ble_template\RVMSIS" -I"C:\MRS_DATA\workspace\ble_template\User\include" -I"C:\MRS_DATA\workspace\ble_template\ble" -I"C:\MRS_DATA\workspace\ble_template\ble\ble_hal\include" -I"C:\MRS_DATA\workspace\ble_template\ble\ble_lib" -I"C:\MRS_DATA\workspace\ble_template\ble\ble_profile\include" -I"C:\MRS_DATA\workspace\ble_template\ble\ble_mode" -I"C:\MRS_DATA\workspace\ble_template\ble\ble_mode\ble_multiCentPeri\include" -I"C:\MRS_DATA\workspace\ble_template\ble\ble_ota\include" -I"C:\MRS_DATA\workspace\ble_template\User\e3mu" -I"C:\MRS_DATA\workspace\ble_template\User\MultiButton" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"
	@	@

