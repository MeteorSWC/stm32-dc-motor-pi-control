#include "usart2.h"
#include <stdio.h>

USART2_RxBuffer_t usart2_rx_buffer = {0};

/* 内部函数：将接收字节写入环形缓冲区 */
static void USART2_RxBuffer_Write(uint8_t data) {
    uint16_t next = (usart2_rx_buffer.head + 1) % USART2_RX_BUFFER_SIZE;
    if (next != usart2_rx_buffer.tail) { /* 非满 */
        usart2_rx_buffer.buf[usart2_rx_buffer.head] = data;
        usart2_rx_buffer.head = next;
    }
    /* 如果满了可以选择丢弃或覆盖，这里选择丢弃不处理 */
}

int USART2_Available(void) {
    return (usart2_rx_buffer.head != usart2_rx_buffer.tail);
}

int USART2_ReadByte(void) {
    GPIO_ResetBits(GPIOA, GPIO_Pin_4);
    if (usart2_rx_buffer.head == usart2_rx_buffer.tail) {
        return -1; /* 无数据 */
    }
    uint8_t data = usart2_rx_buffer.buf[usart2_rx_buffer.tail];
    usart2_rx_buffer.tail = (usart2_rx_buffer.tail + 1) % USART2_RX_BUFFER_SIZE;
    return data;
}


/* USART2 初始化 */
void USART2_Init(uint32_t baudrate) {
    /* 1. 使能外设时钟：GPIOA 与 USART2 在 APB2 与 APB1 上 */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);

    /* 2. 配置 GPIOA: PA2 (TX) 推挽复用，PA3 (RX) 浮空输入或上拉 */
    GPIO_InitTypeDef gpio;
    /* TX - PA2 */
    gpio.GPIO_Pin   = GPIO_Pin_2;
    gpio.GPIO_Speed = GPIO_Speed_50MHz;
    gpio.GPIO_Mode  = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOA, &gpio);

    /* RX - PA3 */
    gpio.GPIO_Pin   = GPIO_Pin_3;
    gpio.GPIO_Mode  = GPIO_Mode_IN_FLOATING; /* 可改为上拉：GPIO_Mode_IPU */
    GPIO_Init(GPIOA, &gpio);

    /* 3. 配置 USART 参数 */
    USART_InitTypeDef usart;
    USART_StructInit(&usart); /* 先给默认值 */
    usart.USART_BaudRate            = baudrate;
    usart.USART_WordLength          = USART_WordLength_8b;
    usart.USART_StopBits            = USART_StopBits_1;
    usart.USART_Parity              = USART_Parity_No;
    usart.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    usart.USART_Mode                = USART_Mode_Rx | USART_Mode_Tx;
    USART_Init(USART2, &usart);

    /* 4. 配置中断（如果需要接收中断）*/
    USART_ITConfig(USART2, USART_IT_RXNE, ENABLE);

    /* NVIC 设置 */
    NVIC_InitTypeDef nvic;
    nvic.NVIC_IRQChannel = USART2_IRQn;
    nvic.NVIC_IRQChannelPreemptionPriority = 2;
    nvic.NVIC_IRQChannelSubPriority        = 2;
    nvic.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&nvic);

    /* 5. 使能 USART2 */
    USART_Cmd(USART2, ENABLE);

    /* 可选：清除标志，避免一开始误进中断 */
    (void)USART2->SR;
    (void)USART2->DR;

    USART_Cmd(USART2, ENABLE);

	// 初始化 PA4 为推挽输出
    GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_4;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP; // 普通推挽输出
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	GPIO_SetBits(GPIOA, GPIO_Pin_4); 
}

/* 发送单字节 */
void USART2_SendByte(uint8_t byte) {
    GPIO_SetBits(GPIOA, GPIO_Pin_4);
    USART_SendData(USART2, byte);
    while (USART_GetFlagStatus(USART2, USART_FLAG_TXE) == RESET) {
        /* 等待发送移出数据寄存器 */
    }
}

/* 发送数组 */
void USART2_SendArray(const uint8_t *data, uint16_t len) {
    GPIO_SetBits(GPIOA, GPIO_Pin_4);
    while (len--) {
        USART2_SendByte(*data++);
    }
}

/* 发送字符串（以 '\0' 结束） */
void USART2_SendString(const char *str) {
    GPIO_SetBits(GPIOA, GPIO_Pin_4);
    while (*str) {
        USART2_SendByte((uint8_t)*str++);
    }
}

/* printf 重定向 */
struct __FILE 
{ 
    int handle; 

}; 

int fputc(int ch, FILE *f) {
    USART2_SendByte((uint8_t)ch);
    return ch;
}

int fgetc(FILE *f) {
    int ch;
    (void)f;

    do {
        ch = USART2_ReadByte();
    } while (ch < 0);

    if (ch == '\r') {
        return '\n';
    }

    return ch;
}

int USART2_ReadLine(char *buffer, uint16_t buffer_len) {
    uint16_t index = 0;
    GPIO_ResetBits(GPIOA, GPIO_Pin_4);
    if ((buffer == NULL) || (buffer_len < 2)) {
        return -1;
    }

    while (1) {
        int ch;

        do {
            ch = USART2_ReadByte();
        } while (ch < 0);

        if ((ch == '\r') || (ch == '\n')) {
            if (index == 0) {
                continue; /* skip leading line endings */
            }
            break;
        }

        buffer[index++] = (char)ch;

        if (index >= (buffer_len - 1)) {
            buffer[index] = '\0';

            /* flush remaining characters until end-of-line */
            while (1) {
                do {
                    ch = USART2_ReadByte();
                } while (ch < 0);

                if ((ch == '\r') || (ch == '\n')) {
                    break;
                }
            }

            return -1;
        }
    }

    buffer[index] = '\0';
    return (int)index;
}




/* USART2 中断服务函数 */
void USART2_IRQHandler(void) {
    if (USART_GetITStatus(USART2, USART_IT_RXNE) != RESET) {
        uint8_t data = (uint8_t)USART_ReceiveData(USART2);
        USART2_RxBuffer_Write(data);
        USART_ClearITPendingBit(USART2, USART_IT_RXNE);
    }
    /* 其它中断类型（如错误）可按需添加处理 */
}