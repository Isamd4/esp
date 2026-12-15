#include "touch_ili2130.h"
#include "driver/i2c_master.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "sensors_master.h"
#include "esp_lcd_touch.h"
#include "esp_lcd_touch_ft5446.h"
#include "esp_lcd_touch_gt911.h"
#include "driver/gpio.h"
#include <stdio.h>
#include <string.h>
#include "esp_err.h"
#define ILI_RX_BYTES 64
#define ILI_TX_BYTES 3
#define SH41_DIVISION_CONSTANT 65535
static const char *TAG= "TOUCH ILI2130";
static esp_lcd_panel_io_handle_t io_handle = NULL;


volatile uint16_t touch_x =0;
volatile uint16_t touch_y =0;
static uint16_t x[1];
static uint16_t y[1];
volatile uint8_t touch_count = 0;
static uint16_t touch_strength[1];
static uint8_t touch_cnt = 0;
uint8_t touch_address = 0x00;
uint16_t interrupt_counter =0;
QueueHandle_t i2c_interrupt_queue_handle;
extern i2c_master_bus_handle_t master_handler;
static esp_lcd_touch_handle_t th;
extern bool master_initialised;
uint8_t read_buffer[64]={0};
uint8_t write_buffer[64]={0};
int touch_controller = 0; //0->ili2130 1->ft5446 2->gt911
i2c_device_config_t ili_slave_config = {
    .device_address = ILI2130_ADDRESS,
    .scl_speed_hz = 320000,
    .dev_addr_length = I2C_ADDR_BIT_LEN_7,

};
static i2c_master_dev_handle_t ili_slave_handler;



int handle_points(uint8_t * input_data){
    if(input_data[0] == 0x48){
        //printf("here\n");
        touch_x = ((uint16_t)input_data[3] << 8) | input_data[2]; 
        touch_x = (touch_x / 16383.0) * CONFIG_LCD_HRES;
        touch_y = ((uint16_t)input_data[5] << 8) | input_data[4];
        touch_y = (touch_y / 16383.0) * (CONFIG_LCD_VRES-5);
        touch_count = input_data[61];
        return 1;
    }else{
        touch_x = 0;
        touch_y = 0;
        touch_count = 0;
        return 0;
    }
    //printf("X: %d Y: %d\n",touch_x, touch_y);
}
int ili2130_read_cdc_data(){
    write_buffer[0] = GET_CDC_DATA;            
    ESP_ERROR_CHECK(i2c_master_transmit_receive(ili_slave_handler,write_buffer,1,read_buffer,3,50));    
    vTaskDelay(10/portTICK_PERIOD_MS);    
    i2c_master_receive(ili_slave_handler, read_buffer,64, 50);        
    
    return handle_points(read_buffer);
}
void init_routine(){
    write_buffer[0] = ILI_RESET;
    ESP_ERROR_CHECK(i2c_master_transmit(ili_slave_handler, write_buffer, 60, 50));
    vTaskDelay(300/portTICK_PERIOD_MS);
   
    write_buffer[0] = MODE_CONTROL;
    write_buffer[1] = 0x00;
    write_buffer[2] = 0x00;
    
    ESP_ERROR_CHECK(i2c_master_transmit(ili_slave_handler, write_buffer, 60, 50));
    //i2c_master_transmit(dev_handle, write_buffer, 60, 500);
    write_buffer[0] = SET_CDC_INITIAL;
    write_buffer[1] = 0x09;//0x01 is good    
    //ESP_ERROR_CHECK(i2c_master_transmit(dev_handle, write_buffer, 2, 50));    
    i2c_master_transmit_receive(ili_slave_handler,write_buffer,2, read_buffer,60,50);
    //i2c_master_receive(dev_handle, read_buffer, 3, 50);   
    write_buffer[0] = GET_CDC_DATA;
  
    ESP_ERROR_CHECK(i2c_master_transmit(ili_slave_handler, write_buffer, 60, 50));
    i2c_master_receive(ili_slave_handler, read_buffer, 3, 50);    
    i2c_master_receive(ili_slave_handler, read_buffer,32, 50);    
    ESP_LOG_BUFFER_HEX(TAG,read_buffer,32);

    
}

void data_flow_cycle(){
    ESP_LOGI(TAG,"DATA FLOW");
    uint8_t message[ILI_TX_BYTES] = {ILI_RESET};
    uint8_t rx_buffer[ILI_RX_BYTES];
    i2c_master_transmit(ili_slave_handler,message,ILI_TX_BYTES-2,50);
    vTaskDelay(300/portTICK_PERIOD_MS);
    message[0] = MODE_CONTROL;
    message[1] = 0x00;
    message[2] = 0x00;
    i2c_master_transmit(ili_slave_handler,message,ILI_TX_BYTES,50);

    message[0] = SET_CDC_INITIAL;
    message[1] = 0x09;
    i2c_master_transmit(ili_slave_handler,message,ILI_TX_BYTES-1,50);

    message[0] = GET_CDC_DATA;
    i2c_master_transmit_receive(ili_slave_handler,message,ILI_TX_BYTES-2,rx_buffer,ILI_RX_BYTES,50);
    i2c_master_receive(ili_slave_handler,rx_buffer,ILI_RX_BYTES,50);
    ESP_LOG_BUFFER_HEX(TAG,rx_buffer,ILI_RX_BYTES);
}
void touch_get_coordinates(){
    uint8_t message[ILI_TX_BYTES-2] = {GET_CDC_DATA};
    uint8_t rx_buffer[ILI_RX_BYTES];
    i2c_master_transmit_receive(ili_slave_handler,message,1,rx_buffer,3,50);
    vTaskDelay(10/portTICK_PERIOD_MS);
    ESP_LOGI(TAG,"REading first phase");
    ESP_LOG_BUFFER_HEX(TAG,rx_buffer,ILI_RX_BYTES);
    ESP_LOGI(TAG,"REading second phase co-ordinates");
    i2c_master_receive(ili_slave_handler,rx_buffer,ILI_RX_BYTES,50);
    ESP_LOG_BUFFER_HEX(TAG,rx_buffer,ILI_RX_BYTES);

}
void init_touch(){
    
    if(!master_initialised){
        init_sensors_master();
    }
    ESP_ERROR_CHECK(i2c_master_bus_add_device(master_handler,&ili_slave_config,&ili_slave_handler));
    ESP_LOGI(TAG,"Hi INIT");
    memset(read_buffer,0,64);
    memset(write_buffer,0,64);
    // uint8_t message[ILI_TX_BYTES] = {GET_PANEL_INFO};
    // uint8_t rx_buffer[ILI_RX_BYTES];

    // ESP_ERROR_CHECK(i2c_master_transmit_receive(ili_slave_handler,message,ILI_TX_BYTES,rx_buffer,ILI_RX_BYTES,50));
    // ESP_LOG_BUFFER_HEX(TAG,rx_buffer,ILI_RX_BYTES);

    // data_flow_cycle();
    // touch_get_coordinates();
        vTaskDelay(5);
    init_routine(); 
    
    i2c_interrupt_queue_handle = xQueueCreate(2,sizeof(uint16_t));
    gpio_config_t io_conf1 = {0};
    io_conf1.intr_type = GPIO_INTR_NEGEDGE;
    //bit mask of the pins, use GPIO4/5 here
    io_conf1.pin_bit_mask = ((1ULL<<GPIO_NUM_13));
    //set as input mode
    io_conf1.mode = GPIO_MODE_INPUT;
    //enable pull-up mode
    io_conf1.pull_up_en = 1;
    //printf("GPIO CONFIG!\n");
    gpio_config(&io_conf1);
    //printf("after gpio conf\n");
    gpio_install_isr_service(0);
}
void init_touch_initial()
{   
    switch(touch_controller){
        case 0: init_touch();
                break;
        case 1: esp_lcd_touch_config_t tp_cfg = {
                .x_max = CONFIG_LCD_HRES,
                .y_max = CONFIG_LCD_VRES,
                .rst_gpio_num = -1,
                .int_gpio_num = -1,
                .levels = {
                    .reset = 0,
                    .interrupt = 1,
                },
                .flags = {
                    .swap_xy = 0,
                    .mirror_x = 1,
                    .mirror_y = 1,
                },
            };  
            
            esp_lcd_panel_io_i2c_config_t io_config = ESP_LCD_TOUCH_IO_I2C_FT5446_CONFIG();
            ESP_ERROR_CHECK(esp_lcd_new_panel_io_i2c(master_handler, &io_config, &io_handle));     
            esp_lcd_touch_new_i2c_ft5446(io_handle, &tp_cfg, &th);
            break;
    case 2: esp_lcd_touch_config_t tp_cfg1 = {
            .x_max = CONFIG_LCD_HRES ,
            .y_max = CONFIG_LCD_VRES,
            .rst_gpio_num = -1,
            .int_gpio_num = -1,
            .levels = {
                    .reset = 0,
                    .interrupt = 0,
            },
            .flags = {
                    .swap_xy = 0,
                    .mirror_x = 0,
                    .mirror_y = 0,
            },
            };
            
            esp_lcd_panel_io_i2c_config_t io_config1 = ESP_LCD_TOUCH_IO_I2C_GT911_CONFIG();
            io_config1.scl_speed_hz = I2C_CLOCK_SPEED;
            io_config1.dev_addr = touch_address;
            printf("using touch address %02X\n", touch_address);
            esp_lcd_new_panel_io_i2c(master_handler, &io_config1, &io_handle);
            vTaskDelay(5);
            esp_lcd_touch_new_i2c_gt911(io_handle, &tp_cfg1, &th);
            break;
    case 3: esp_lcd_touch_config_t tp_cfg2 = {
            .x_max = CONFIG_LCD_HRES ,
            .y_max = CONFIG_LCD_VRES,
            .rst_gpio_num = -1,
            .int_gpio_num = -1,
            .levels = {
                    .reset = 0,
                    .interrupt = 0,
            },
            .flags = {
                    .swap_xy = 0,
                    .mirror_x = 0,
                    .mirror_y = 0,
            },
            };
            
            esp_lcd_panel_io_i2c_config_t io_config2 = ESP_LCD_TOUCH_IO_I2C_GT911_CONFIG2();
            io_config2.scl_speed_hz = I2C_CLOCK_SPEED;
            esp_lcd_new_panel_io_i2c(master_handler, &io_config2, &io_handle);
            vTaskDelay(5);
            esp_lcd_touch_new_i2c_gt911(io_handle, &tp_cfg2, &th);
            break;
    default: printf("touch controller not defined, we might be in EOL test\n");
    break;
    }
#if defined(GT911)
    printf("elcrow is defined\n");
    //ESP_LOGI(t_TAG, "Initiating touchscreen");

    esp_lcd_touch_config_t tp_cfg = {
	.x_max = LCD_H_RES ,
	.y_max = LCD_V_RES,
	.rst_gpio_num = -1,
	.int_gpio_num = -1,
	.levels = {
			.reset = 0,
			.interrupt = 0,
	},
	.flags = {
			.swap_xy = 0,
			.mirror_x = 0,
			.mirror_y = 0,
	},
    };
	
	esp_lcd_panel_io_i2c_config_t io_config = ESP_LCD_TOUCH_IO_I2C_GT911_CONFIG();
    io_config.scl_speed_hz = I2C_CLOCK_SPEED;
	esp_lcd_new_panel_io_i2c(bus_handle, &io_config, &io_handle);
    vTaskDelay(5);
	esp_lcd_touch_new_i2c_gt911(io_handle, &tp_cfg, &th);

#endif //GT911
#if defined(ILI2130)    
if(bus_initialized ==true){
    init_ili2130(bus_handle);
}else{
    init_i2c_bus(1);
    init_ili2130(bus_handle);
}
#endif //ILI2130
#if defined(FT5446)
    esp_lcd_touch_config_t tp_cfg = {
        .x_max = CONFIG_LCD_HRES,
        .y_max = CONFIG_LCD_VRES,
        .rst_gpio_num = -1,
        .int_gpio_num = -1,
        .levels = {
            .reset = 0,
            .interrupt = 1,
        },
        .flags = {
            .swap_xy = 0,
            .mirror_x = 1,
            .mirror_y = 1,
        },
    };  
    
    esp_lcd_panel_io_i2c_config_t io_config = ESP_LCD_TOUCH_IO_I2C_FT5446_CONFIG();
    ESP_ERROR_CHECK(esp_lcd_new_panel_io_i2c(bus_handle, &io_config, &io_handle));     
    esp_lcd_touch_new_i2c_ft5446(io_handle, &tp_cfg, &th);

#endif         //FT5446   
}

/**
 * @brief Scans i2c bus to find the correct touch controller
 * 
 * @return int 0->ili2130, 1->ft5446 2->gt911
 */
int scan_for_touchcontroller(){
    int retval = -1;
    for(int i=0;i<127;i++){
       //printf("what is going on\n");
        if(i2c_master_probe(master_handler,i,100) == ESP_OK){
            if(i != 0x00 && i != 0x44 && i !=0x20){
                if(i==0x62){
                    retval = 0;
                }else
                if(i==0x38){
                    retval = 1;
                }else
                if(i==0x5D){
                    touch_address = 0x5D;
                    retval = 2;
                }else
                if(i ==0x14){
                    touch_address = 0x14;
                    retval = 2;
                }else{
                    touch_address = (uint8_t) i;
                    retval = 2;
                }

            }
            //printf("found i2c device at: %02X\n", i);
        }
    }
    
    return retval;
}
uint64_t interrupt_error_counter =0;
static esp_err_t touchpad_read(uint16_t *x, uint16_t *y, uint16_t *touch_strength, uint8_t *touch_cnt, uint8_t max_num)
{
	esp_err_t error = ESP_OK;

	//ESP_LOGI(t_TAG, "Touchpad read");

	error = esp_lcd_touch_read_data(th);	
    esp_lcd_touch_get_coordinates(th, x, y, touch_strength, touch_cnt, 1);

	//ESP_LOGI("Touchpad_read","x: %d, y: %d, Strength: %d, Count: %d, Is pressed: %d", (int)x[0], (int)y[0],(int) touch_strength,(int) *touch_cnt, (int)touchpad_pressed);

	return error;
}

void touchpad_read_ili2130(uint16_t *x, uint16_t *y, uint16_t *touch_strength, uint8_t *touch_cnt, uint8_t max_num){ 
        
        if(ili2130_read_cdc_data()){  //if no interrupt but touch data                    
            interrupt_error_counter++;
            if(interrupt_error_counter%100 == 0){
                //printf("interrupt errors: %lld\n", interrupt_error_counter);
            }
        }        
    //}


    if(touch_count > 0){        
        *touch_cnt = 1;
        x[0] = touch_x;// divide by disp size!
        y[0] = touch_y;
        //printf("what this????\n");
    }else{
        *touch_cnt = 0;
    }
    taskYIELD();
}
void touchscreen_read(lv_indev_t *drv, lv_indev_data_t *data)
{
    //printf("called ts read\n");
    if(touch_controller == -1 ) {
	    /* Touch controller is not connected, we might be in EOL test. Do
	     * not attempt to do any further reads, as underlying code will
	     * crash */
        data->state = LV_INDEV_STATE_RELEASED;
        data->point.x = 0;
		data->point.y = 0;
	    return;
    } else if(touch_controller == 0){
        touchpad_read_ili2130(x, y, touch_strength, &touch_cnt, 1);
    }else{
        ESP_ERROR_CHECK(touchpad_read(x, y, touch_strength, &touch_cnt, 1));
    }
    // printf("in read touch\n");
	if(touch_cnt > 0)
	{
        //printf("setting data points for indev!\n");
		data->point.x = x[0];
		data->point.y = y[0];
		data->state = LV_INDEV_STATE_PRESSED;
        //printf("x: %ld, y: %ld\n", data->point.x, data->point.y);
	}
	else
	{
		data->state = LV_INDEV_STATE_RELEASED;
	}
}