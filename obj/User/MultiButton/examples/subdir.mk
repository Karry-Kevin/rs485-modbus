################################################################################
# MRS Version: 1.9.2
# 自动生成的文件。不要编辑！
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../User/MultiButton/examples/example_callback.c \
../User/MultiButton/examples/example_poll.c 

OBJS += \
./User/MultiButton/examples/example_callback.o \
./User/MultiButton/examples/example_poll.o 

C_DEPS += \
./User/MultiButton/examples/example_callback.d \
./User/MultiButton/examples/example_poll.d 


# Each subdirectory must supply rules for building sources it contributes
User/MultiButton/examples/%.o: ../User/MultiButton/examples/%.c
	@	@	riscv-none-embed-gcc -march=rv32imac -mabi=ilp32 -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized  -g -DDEBUG=1 -DCH592 -I"C:\MRS_DATA\workspace\ble_template\StdPeriphDriver\inc" -I"C:\MRS_DATA\workspace\ble_template\RVMSIS" -I"C:\MRS_DATA\workspace\ble_template\User\include" -I"C:\MRS_DATA\workspace\ble_template\ble" -I"C:\MRS_DATA\workspace\ble_template\ble\ble_hal\include" -I"C:\MRS_DATA\workspace\ble_template\ble\ble_lib" -I"C:\MRS_DATA\workspace\ble_template\ble\ble_profile\include" -I"C:\MRS_DATA\workspace\ble_template\ble\ble_mode" -I"C:\MRS_DATA\workspace\ble_template\ble\ble_mode\ble_multiCentPeri\include" -I"C:\MRS_DATA\workspace\ble_template\ble\ble_ota\include" -I"C:\MRS_DATA\workspace\ble_template\User\e3mu" -I"C:\MRS_DATA\workspace\ble_template\User\MultiButton" -std=gnu99 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"
	@	@

