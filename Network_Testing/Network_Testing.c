#include <stdio.h>
#include "pico/stdlib.h"

#include "port_common.h"

#include "wizchip_conf.h"
#include "wizchip_spi.h"

#include "httpServer.h"
#include "web_page.h"

#include "quadrature_encoder.pio.h"

#include <string.h>

/* Network */
static wiz_NetInfo g_net_info = {
    .mac = {0x00, 0x08, 0xDC, 0x12, 0x34, 0x56}, // MAC address
    .ip = {10, 101, 1, 101},                     // IP address
    .sn = {255, 255, 255, 0},                    // Subnet Mask
    .gw = {192, 168, 11, 1},                     // Gateway
    .dns = {8, 8, 8, 8},                         // DNS server
};

volatile int g_encoder_value = 0;

/* Buffer */
#define ETHERNET_BUF_MAX_SIZE (1024 * 2)

/* Socket */
#define HTTP_SOCKET_MAX_NUM 4

// Base pin to connect the A phase of the encoder.
// The B phase must be connected to the next pin
#define encoder_pin_AB 10

#define button_pin 12

// we don't really need to keep the offset, as this program must be loaded
// at offset 0
#define quadrature_pio_offset 0

/* HTTP */
static uint8_t g_http_send_buf[ETHERNET_BUF_MAX_SIZE] = {
    0,
};
static uint8_t g_http_recv_buf[ETHERNET_BUF_MAX_SIZE] = {
    0,
};
static uint8_t g_http_socket_num_list[HTTP_SOCKET_MAX_NUM] = {0, 1, 2, 3};

int count = 0;
uint8_t predefined_get_cgi_processor(uint8_t *uri_name, uint8_t *buf, uint16_t *len)
{
    if (strstr((char *)uri_name, "encoder.cgi"))
    {

        sprintf((char *)buf, "{\"enc\":%d}", g_encoder_value);

        *len = strlen((char *)buf);
        return 1;
    }

    return 0;
}

int main()
{
    stdio_init_all();

    /* Initialize */
    uint8_t i = 0;

    int32_t encoder_value = 0;

    stdio_init_all();
    sleep_ms(3000);
    wizchip_spi_initialize();
    wizchip_cris_initialize();

    wizchip_reset();
    wizchip_initialize();
    wizchip_check();

    network_initialize(g_net_info);

    httpServer_init(g_http_send_buf, g_http_recv_buf, HTTP_SOCKET_MAX_NUM, g_http_socket_num_list);

    /* Get network information */
    print_network_information(g_net_info);

    /* Register web page */
    reg_httpServer_webContent("index.html", index_page);

    // Set up PIO programs
    PIO encoder_pio = pio1;

    pio_add_program(encoder_pio, &quadrature_encoder_program);
    quadrature_encoder_program_init(encoder_pio, quadrature_pio_offset,
                                    encoder_pin_AB, 0);

    /* Infinite loop */
    while (1)
    {
        /* Run HTTP server */
        for (i = 0; i < HTTP_SOCKET_MAX_NUM; i++)
        {
            httpServer_run(i);
        }

        printf("Hello, world!\n");
        sleep_ms(1000);

        g_encoder_value = quadrature_encoder_get_count(encoder_pio,
                                                       quadrature_pio_offset);

        printf("Encoder Value: %d\n", g_encoder_value);
    }
}
