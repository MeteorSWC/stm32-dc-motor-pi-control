#ifndef __USART2_H
#define __USART2_H

#include "stm32f10x.h"
#include <stdio.h>
#ifdef __cplusplus
extern "C" {
#endif

/* 简单环形缓冲区长度，可根据需要调整 */
#define USART2_RX_BUFFER_SIZE   128

/* 接收缓冲区结构体 */
typedef struct {
    volatile uint16_t head;
    volatile uint16_t tail;
    volatile uint8_t  buf[USART2_RX_BUFFER_SIZE];
} USART2_RxBuffer_t;

/* 外部导出缓冲区与标志 */
extern USART2_RxBuffer_t usart2_rx_buffer;

/* 初始化函数：可传入期望的波特率，如 115200 */
void USART2_Init(uint32_t baudrate);

/* 发送单字节 */
void USART2_SendByte(uint8_t byte);

/* 发送数组 */
void USART2_SendArray(const uint8_t *data, uint16_t len);

/* 发送以 '\0' 结尾的字符串 */
void USART2_SendString(const char *str);

/* 从环形缓冲区读取一个字节，若无数据返回 -1 */
int USART2_ReadByte(void);

/* 判断是否有数据 */
int USART2_Available(void);

/* 可选：用于 printf 重定向 */
int fputc(int ch, FILE *f);

/* 可选：用于 scanf 重定向 */
int fgetc(FILE *f);

/* 通过 USART2 接收字符串，返回接收到的长度，若超出缓冲区，返回 -1 */
int USART2_ReadLine(char *buffer, uint16_t buffer_len);

#ifdef __cplusplus
}
#endif

#endif /* __USART2_H */