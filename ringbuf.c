#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

typedef struct
{
    uint8_t *buffer;
    uint16_t size;
    uint16_t head;
    uint16_t tail;
    uint16_t count;
} ringbuf_t;

/* Initialize buffer */
int ringbuf_init(ringbuf_t *rb, uint16_t size)
{
    rb->buffer = (uint8_t *)malloc(size * sizeof(uint8_t));

    if (rb->buffer == NULL)
        return -1;

    rb->size = size;
    rb->head = 0;
    rb->tail = 0;
    rb->count = 0;

    return 0;
}

/* Write */
int ringbuf_write(ringbuf_t *rb, uint8_t data)
{
    if (rb->count == rb->size)
        return -1;

    rb->buffer[rb->head] = data;
    rb->head = (rb->head + 1) % rb->size;
    rb->count++;

    return 0;
}

/* Read */
int ringbuf_read(ringbuf_t *rb, uint8_t *data)
{
    if (rb->count == 0)
        return -1;

    *data = rb->buffer[rb->tail];
    rb->tail = (rb->tail + 1) % rb->size;
    rb->count--;

    return 0;
}

int main()
{
    ringbuf_t rb;
    uint16_t size;
    int choice;
    uint8_t data;

    printf("\n");
    printf("Enter buffer size: ");
    scanf("%hu", &size);
    printf("\n");

    if (ringbuf_init(&rb, size) != 0)
    {
        printf("Memory allocation failed\n");
        return 1;
    }

    while (1)
    {
        printf("------------------------");
        printf("\n--- Ring Buffer Menu ---\n");
        printf("------------------------\n");
        printf("1. Write Data\n");
        printf("2. Read Data\n");
        printf("3. Show Count\n");
        printf("4. Exit\n");
        printf("------------------------\n\n");
        
        printf("Enter choice: ");
        scanf("%d", &choice);
        
        
        printf("\n");
       
        switch(choice)
        {
            case 1:
                printf("Enter data (Hex): 0x");
                scanf("%hhx", &data);
                printf("\n");

                if (ringbuf_write(&rb, data) == 0)
                {
                    printf("[WRITE] 0x%02X -> OK (count=%u)",data, rb.count);

                    if (rb.count == rb.size)
                    {
                        printf(" FULL");
                    }

                    printf("\n\n");
                }
                else
                {
                    printf("[WRITE] 0x%02X -> FAIL (buffer full)\n\n",data);
                }
                break;

            case 2:
                uint8_t read_data;

                if (ringbuf_read(&rb, &read_data) == 0)
                {
                    printf("[READ] -> 0x%02X (count=%u)\n\n",read_data, rb.count);
                }
                else
                {   
                    printf("[READ] (empty) -> FAIL (buffer empty)\n\n");
                }
                break;
    

            case 3:
        
                printf("Current Count = %u\n\n", rb.count);
                break;
        

            case 4:
          
                free(rb.buffer);
                return 0;

            default : printf("Please enter correct choice...\n\n");
            break;
        }
    }
    return 0;
}