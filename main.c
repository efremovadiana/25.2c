#include "deque.h"
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

static deque **queues = NULL;
static int queue_count = 0;
static int current_queue = -1;

// Вывод всех очередей
static void print_all_queues(void)
{
    if (queue_count == 0)
    {
        printf("Нет созданных очередей\n");
        return;
    }

    for (int i = 0; i < queue_count; i++)
    {
        printf("Очередь %d: ", i);
        deque_print(queues[i]);
        printf("\n");
    }
}

// Освобождение всех очередей при выходе
static void cleanup_all_queues(void)
{
    for (int i = 0; i < queue_count; i++)
    {
        deque_free(queues[i]);
    }
    free(queues);
}

int main(void)
{
    setlocale(LC_ALL, "Russian");

    int choice, data, src;

    while (1)
    {

        printf("МЕНЮ УПРАВЛЕНИЯ\n");

        printf("1. Создать новую пустую очередь \n");
        printf("2. Создать копию очереди \n");
        printf("3. Выбрать очередь для работы \n");
        printf("4. Добавить в НАЧАЛО очереди \n");
        printf("5. Добавить в КОНЕЦ очереди \n");
        printf("6. Удалить из НАЧАЛА очереди \n");
        printf("7. Удалить из КОНЦА очереди \n");
        printf("8. Показать ВЫБРАННУЮ очередь \n");
        printf("9. Показать ВСЕ очереди \n");
        printf("0. Выход \n");
        printf("Ваш выбор: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:  // Создание новой пустой очереди
            {
                deque **temp = realloc(queues, (queue_count + 1) * sizeof(deque*));
                if (!temp)
                {
                    printf("ОШИБКА: Не удалось выделить память\n");
                    break;
                }
                queues = temp;

                queues[queue_count] = deque_init();
                if (!queues[queue_count])
                {
                    printf("ОШИБКА: Не удалось создать очередь\n");
                    break;
                }

                printf("Создана очередь %d\n", queue_count);
                queue_count++;
                break;
            }

            case 2:  // Создание копии
            {
                if (queue_count == 0)
                {
                    printf("ОШИБКА: Нет существующих очередей для копирования\n");
                    break;
                }

                printf("Введите номер очереди для копирования (0-%d): ", queue_count - 1);
                scanf("%d", &src);

                if (src < 0 || src >= queue_count)
                {
                    printf("ОШИБКА: Неверный номер очереди\n");
                    break;
                }

                deque **temp = realloc(queues, (queue_count + 1) * sizeof(deque*));
                if (!temp)
                {
                    printf("ОШИБКА: Не удалось выделить память\n");
                    break;
                }
                queues = temp;

                queues[queue_count] = deque_copy(queues[src]);
                if (!queues[queue_count])
                {
                    printf("ОШИБКА: Не удалось скопировать очередь\n");
                    break;
                }

                printf("Создана копия очереди %d как очередь %d\n", src, queue_count);
                queue_count++;
                break;
            }

            case 3:  // Выбор очереди
            {
                if (queue_count == 0)
                {
                    printf("ОШИБКА: Нет созданных очередей\n");
                    break;
                }

                printf("Доступные очереди: 0-%d\n", queue_count - 1);
                printf("Введите номер очереди: ");
                scanf("%d", &current_queue);

                if (current_queue < 0 || current_queue >= queue_count)
                {
                    printf("ОШИБКА: Неверный номер очереди\n");
                    current_queue = -1;
                }
                else
                {
                    printf("Выбрана очередь %d\n", current_queue);
                    printf("Содержимое: ");
                    deque_print(queues[current_queue]);
                    printf("\n");
                }
                break;
            }

            case 4:  // Добавление в начало
            {
                if (current_queue == -1)
                {
                    printf("ОШИБКА: Сначала выберите очередь (пункт 3)\n");
                    break;
                }

                printf("Введите число: ");
                scanf("%d", &data);

                if (deque_push_front(queues[current_queue], data))
                    printf("ОШИБКА: Не удалось добавить элемент\n");
                else
                    printf("Добавлено %d в НАЧАЛО очереди %d\n", data, current_queue);
                break;
            }

            case 5:  // Добавление в конец
            {
                if (current_queue == -1)
                {
                    printf("ОШИБКА: Сначала выберите очередь (пункт 3)\n");
                    break;
                }

                printf("Введите число: ");
                scanf("%d", &data);

                if (deque_push_back(queues[current_queue], data))
                    printf("ОШИБКА: Не удалось добавить элемент\n");
                else
                    printf("Добавлено %d в КОНЕЦ очереди %d\n", data, current_queue);
                break;
            }

            case 6:  // Удаление из начала
            {
                if (current_queue == -1)
                {
                    printf("ОШИБКА: Сначала выберите очередь (пункт 3)\n");
                    break;
                }

                if (deque_pop_front(queues[current_queue], &data))
                    printf("ОШИБКА: Очередь пуста или ошибка удаления\n");
                else
                    printf("Удалено %d из НАЧАЛА очереди %d\n", data, current_queue);
                break;
            }

            case 7:  // Удаление из конца
            {
                if (current_queue == -1)
                {
                    printf("ОШИБКА: Сначала выберите очередь (пункт 3)\n");
                    break;
                }

                if (deque_pop_back(queues[current_queue], &data))
                    printf("ОШИБКА: Очередь пуста или ошибка удаления\n");
                else
                    printf("Удалено %d из КОНЦА очереди %d\n", data, current_queue);
                break;
            }

            case 8:  // Показать выбранную очередь
            {
                if (current_queue == -1)
                {
                    printf("ОШИБКА: Сначала выберите очередь (пункт 3)\n");
                    break;
                }

                printf("Выбранная очередь %d: ", current_queue);
                deque_print(queues[current_queue]);
                printf("\n");
                break;
            }

            case 9:  // Показать все очереди
            {
                print_all_queues();
                break;
            }

            case 0:  // Выход
            {
                cleanup_all_queues();
                return 0;
            }

            default:
                printf("ОШИБКА: Неверный выбор. Попробуйте снова.\n");
        }
    }

    return 0;
}
