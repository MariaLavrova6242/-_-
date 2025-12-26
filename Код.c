#define _CRT_SECURE_NO_DEPRECATE
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <string.h>

struct GraphicTable {
    char proizvod[50];  // Производитель
    char typet[5];      // тип
    char matrix[5];     // технология изготовления матрицы
    char format[4];     // формат
    long int press;     // чувствительность к нажатию
    float permission;   // разрешение планшета
    char oc[3];         // поддерживаемые ОС
    char typep[2];      // тип подключения
    double width;       // ширина рабочей области (мм)
    char input[2];      // способ ввода
    char color[20];     // цвет
    int button;         // количество кнопок
};
typedef struct GraphicTable GT;


/*<<<<<<<< ОЧИСТКА БУФЕРА ВВОДА >>>>>>>>>*/
void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/*<<<<<<<< ВВОД >>>>>>>>>*/


void fill_array(GT* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf(" Графический планшет  №%d\n", i + 1);

        printf("Введите производителя (пробел заменяется '_'): ");
        scanf("%49s", arr[i].proizvod);
        clear_input_buffer(); 

        printf("Тип: ");
        scanf("%4s", arr[i].typet);
        clear_input_buffer(); 

        printf("Технология изготовления матрицы: ");
        scanf("%4s", arr[i].matrix);
        clear_input_buffer(); 

        printf("Формат: ");
        scanf("%3s", arr[i].format);
        clear_input_buffer(); 

        printf("Чувствительность к нажатию: ");
        scanf("%ld", &arr[i].press);
        clear_input_buffer(); 
        while (arr[i].press <= 0) {
            printf("Некорректные данные. Введите чувствительность снова: ");
            scanf("%ld", &arr[i].press);
            clear_input_buffer();
        }

        printf("Разрешение планшета: ");
        scanf("%f", &arr[i].permission);
        clear_input_buffer();
        while (arr[i].permission <= 0) {
            printf("Некорректные данные. Введите разрешение снова: ");
            scanf("%f", &arr[i].permission);
            clear_input_buffer(); 
        }

        printf("Поддерживаемые ОС: ");
        scanf("%2s", arr[i].oc);
        clear_input_buffer(); 

        printf("Тип подключения: ");
        scanf("%1s", arr[i].typep);
        clear_input_buffer(); 

        printf("Ширина рабочей области (мм): ");
        scanf("%lf", &arr[i].width);
        clear_input_buffer();
        while (arr[i].width <= 0) {
            printf("Некорректные данные. Введите ширину снова: ");
            scanf("%lf", &arr[i].width);
            clear_input_buffer(); 
        }

        printf("Способ ввода: ");
        scanf("%1s", arr[i].input);
        clear_input_buffer(); 
        printf("Цвет: ");
        scanf("%19s", arr[i].color);
        clear_input_buffer(); 

        printf("Количество кнопок: ");
        scanf("%d", &arr[i].button);
        clear_input_buffer(); 
        while (arr[i].button <= 0) {
            printf("Некорректные данные. Введите количество кнопок снова: ");
            scanf("%d", &arr[i].button);
            clear_input_buffer();
        }
    }
}

/*<<<<<<<< ВЫВОД >>>>>>>>>*/

void print_GT(GT p) {
    printf("| %-12s | %-4s | %-4s | %-4s | %6ld | %7.1f | %-2s | %-2s | %7.1lf | %-2s | %-10s | %3d |\n",
        p.proizvod,
        p.typet,
        p.matrix,
        p.format,
        p.press,
        p.permission,
        p.oc,
        p.typep,
        p.width,
        p.input,
        p.color,
        p.button);
}

/*<<<<<<<< ВЫВОД ЗАГОЛОВКА >>>>>>>>>*/

void print_table_header() {
    printf("| %-12s | %-4s | %-4s | %-4s | %-6s | %-7s | %-2s | %-2s | %-7s | %-2s | %-10s | %-3s |\n",
        "Производитель", "Тип", "Матр", "Форм", "Наж", "Разр", "ОС", "Под", "Ширина", "Вв", "Цвет", "Кнп");
    printf("----------------------------------------------------------------------------------------------------------\n");
}

void print_array(GT* arr, int size) {
    print_table_header();
    for (int i = 0; i < size; i++)
        print_GT(arr[i]);
}

/*<<<<<<<<< ПОИСК ПО ОДНОМУ ИЛИ ДВУМ ПОЛЯМ >>>>>>>>>*/

void two_field_search(GT* arr, int size, float permis, double wid, int use_permission, int use_width) {
    int found = 0;
    for (int i = 0; i < size; i++) {
        if (use_permission && (arr[i].permission < permis - 0.001f || arr[i].permission > permis + 0.001f))
            continue;
        if (use_width && (arr[i].width < wid - 0.001 || arr[i].width > wid + 0.001))
            continue;
        print_GT(arr[i]);
        found = 1;
    }
    if (!found) {
        printf("Записи не найдены\n");
    }
}

void search_by_permission(GT* arr, int size, float target_permis) {
    two_field_search(arr, size, target_permis, 0.0, 1, 0);
}

void search_by_width(GT* arr, int size, double target_wid) {
    two_field_search(arr, size, 0.0, target_wid, 0, 1);
}

/* ===== СОРТИРОВКИ ===== */

int compare_proizvod(const void* a, const void* b) {
    return strcmp(((GT*)a)->proizvod, ((GT*)b)->proizvod);
}

int compare_color(const void* a, const void* b) {
    return strcmp(((GT*)a)->color, ((GT*)b)->color);
}

int compare_permission(const void* a, const void* b) {
    float p1 = ((GT*)a)->permission;
    float p2 = ((GT*)b)->permission;
    return (p1 > p2) - (p1 < p2);
}

int compare_width(const void* a, const void* b) {
    double w1 = ((GT*)a)->width;
    double w2 = ((GT*)b)->width;
    return (w1 > w2) - (w1 < w2);
}

int compare_button(const void* a, const void* b) {
    return ((GT*)a)->button - ((GT*)b)->button;
}

int compare_press(const void* a, const void* b) {
    long p1 = ((GT*)a)->press;
    long p2 = ((GT*)b)->press;
    return (p1 > p2) - (p1 < p2);
}

int compare_proizvod_nocase(const void* a, const void* b) {
    return _stricmp(((GT*)a)->proizvod, ((GT*)b)->proizvod);
}

int compare_color_nocase(const void* a, const void* b) {
    return _stricmp(((GT*)a)->color, ((GT*)b)->color);
}

void sort_by_color(GT* arr, int size) {
    qsort(arr, size, sizeof(GT), compare_color);
}

void sort_by_proizvod(GT* arr, int size) {
    qsort(arr, size, sizeof(GT), compare_proizvod);
}
/*<<<<<<<< ИЗМЕНЕНИЕ ЗАПИСИ >>>>>>>>>*/

void modify_record(GT* arr, int index, int size) {
    if (index < 0 || index >= size) {
        printf("Нет такого поля.\n");
        return;
    }
    printf("Введите новые данные для записи №%d\n", index);

    printf("Компания: ");
    scanf("%49s", arr[index].proizvod);
    clear_input_buffer();

    printf("Тип: ");
    scanf("%4s", arr[index].typet);
    clear_input_buffer(); 

    printf("Технология изготовления матрицы: ");
    scanf("%4s", arr[index].matrix);
    clear_input_buffer(); 

    printf("Формат: ");
    scanf("%3s", arr[index].format);
    clear_input_buffer(); 

    printf("Чувствительность к нажатию: ");
    scanf("%ld", &arr[index].press);
    clear_input_buffer();
    while (arr[index].press <= 0) {
        printf("Некорректно, введите снова: ");
        scanf("%ld", &arr[index].press);
        clear_input_buffer(); 
    }

    printf("Разрешение планшета: ");
    scanf("%f", &arr[index].permission);
    clear_input_buffer(); 
    while (arr[index].permission <= 0) {
        printf("Некорректно, введите снова: ");
        scanf("%f", &arr[index].permission);
        clear_input_buffer(); 
    }

    printf("Поддержка ОС: ");
    scanf("%2s", arr[index].oc);
    clear_input_buffer();

    printf("Тип подключения: ");
    scanf("%1s", arr[index].typep);
    clear_input_buffer(); 

    printf("Ширина рабочей области (мм): ");
    scanf("%lf", &arr[index].width);
    clear_input_buffer(); 
    while (arr[index].width <= 0) {
        printf("Некорректно, введите снова: ");
        scanf("%lf", &arr[index].width);
        clear_input_buffer(); 
    }

    printf("Способ ввода: ");
    scanf("%1s", arr[index].input);
    clear_input_buffer(); 

    printf("Цвет: ");
    scanf("%19s", arr[index].color);
    clear_input_buffer(); 

    printf("Количество кнопок: ");
    scanf("%d", &arr[index].button);
    clear_input_buffer(); 
    while (arr[index].button <= 0) {
        printf("Некорректно, введите снова: ");
        scanf("%d", &arr[index].button);
        clear_input_buffer();
    }
}

/*<<<<<<<< ФАЙЛ >>>>>>>>>*/

void save_to_file(const char* name, GT* arr, int size) {
    FILE* f = fopen(name, "w");
    if (!f) {
        printf("Не удалось открыть файл!\n");
        return;
    }

    fprintf(f, "| %-15s | %-4s | %-4s | %-3s | %-7s | %-8s | %-2s | %-1s | %-8s | %-1s | %-10s | %-6s |\n",
        "Proizvoditel", "Type", "Matr", "Fmt", "Press", "Perm", "OS", "P", "Width", "I", "Color", "Btn");
    fprintf(f, "------------------------------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < size; i++) {
        fprintf(f, "| %-15s | %-4s | %-4s | %-3s | %7ld | %8.1f | %-2s | %-1s | %8.1lf | %-1s | %-10s | %6d |\n",
            arr[i].proizvod,
            arr[i].typet,
            arr[i].matrix,
            arr[i].format,
            arr[i].press,
            arr[i].permission,
            arr[i].oc,
            arr[i].typep,
            arr[i].width,
            arr[i].input,
            arr[i].color,
            arr[i].button);
    }

    fclose(f);
    printf("Данные успешно сохранены в файл %s\n", name);
}

void modify_record_in_file(const char* filename, int record_index) {
    FILE* f = fopen(filename, "r");
    if (!f) {
        printf("Не удалось открыть файл!\n");
        return;
    }

    char lines[1000][256];
    int count = 0;

    while (fgets(lines[count], sizeof(lines[count]), f)) {
        lines[count][strcspn(lines[count], "\r\n")] = 0;
        count++;
    }
    fclose(f);

    int file_index = record_index + 2;
    if (file_index >= count) {
        printf("Запись с таким индексом не найдена.\n");
        return;
    }

    GT temp;
    if (sscanf(lines[file_index],
        "| %49s | %4s | %4s | %3s | %ld | %f | %2s | %1s | %lf | %1s | %19s | %d |",
        temp.proizvod, temp.typet, temp.matrix, temp.format,
        &temp.press, &temp.permission, temp.oc, temp.typep,
        &temp.width, temp.input, temp.color, &temp.button) != 12) {
        printf("Ошибка формата записи.\n");
        return;
    }

    printf("Изменяем запись №%d\n", record_index);
    modify_record(&temp, 0, 1);

    snprintf(lines[file_index], sizeof(lines[file_index]),
        "| %-15s | %-4s | %-4s | %-3s | %7ld | %8.1f | %-2s | %-1s | %8.1lf | %-1s | %-10s | %6d |",
        temp.proizvod,
        temp.typet,
        temp.matrix,
        temp.format,
        temp.press,
        temp.permission,
        temp.oc,
        temp.typep,
        temp.width,
        temp.input,
        temp.color,
        temp.button);

    f = fopen(filename, "w");
    if (!f) {
        printf("Не удалось открыть файл для записи!\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        fprintf(f, "%s\n", lines[i]);
    }
    fclose(f);
    printf("Запись успешно изменена в файле.\n");
}

void add_records_to_file(const char* filename, int new_records_count) {
    FILE* f = fopen(filename, "a");
    if (!f) {
        printf("Не удалось открыть файл %s для записи!\n", filename);
        return;
    }

    GT new_tablet;

    for (int i = 0; i < new_records_count; i++) {
        printf("\nНовый графический планшет №%d\n", i + 1);

        printf("Введите производителя: ");
        scanf("%49s", new_tablet.proizvod);
        clear_input_buffer();

        printf("Тип: ");
        scanf("%4s", new_tablet.typet);
        clear_input_buffer();

        printf("Технология изготовления матрицы: ");
        scanf("%4s", new_tablet.matrix);
        clear_input_buffer();

        printf("Формат: ");
        scanf("%3s", new_tablet.format);
        clear_input_buffer();

        printf("Чувствительность к нажатию: ");
        scanf("%ld", &new_tablet.press);
        clear_input_buffer();
        while (new_tablet.press <= 0) {
            printf("Некорректно. Введите снова: ");
            scanf("%ld", &new_tablet.press);
            clear_input_buffer();
        }

        printf("Разрешение планшета: ");
        scanf("%f", &new_tablet.permission);
        clear_input_buffer();
        while (new_tablet.permission <= 0) {
            printf("Некорректно. Введите снова: ");
            scanf("%f", &new_tablet.permission);
            clear_input_buffer();
        }

        printf("Поддерживаемые ОС: ");
        scanf("%2s", new_tablet.oc);
        clear_input_buffer();

        printf("Тип подключения: ");
        scanf("%1s", new_tablet.typep);
        clear_input_buffer();

        printf("Ширина рабочей области (мм): ");
        scanf("%lf", &new_tablet.width);
        clear_input_buffer();
        while (new_tablet.width <= 0) {
            printf("Некорректно. Введите снова: ");
            scanf("%lf", &new_tablet.width);
            clear_input_buffer();
        }

        printf("Способ ввода: ");
        scanf("%1s", new_tablet.input);
        clear_input_buffer();

        printf("Цвет: ");
        scanf("%19s", new_tablet.color);
        clear_input_buffer();

        printf("Количество кнопок: ");
        scanf("%d", &new_tablet.button);
        clear_input_buffer();
        while (new_tablet.button <= 0) {
            printf("Некорректно. Введите снова: ");
            scanf("%d", &new_tablet.button);
            clear_input_buffer();
        }

        fprintf(f, "| %-15s | %-4s | %-4s | %-3s | %7ld | %8.1f | %-2s | %-1s | %8.1lf | %-1s | %-10s | %6d |\n",
            new_tablet.proizvod,
            new_tablet.typet,
            new_tablet.matrix,
            new_tablet.format,
            new_tablet.press,
            new_tablet.permission,
            new_tablet.oc,
            new_tablet.typep,
            new_tablet.width,
            new_tablet.input,
            new_tablet.color,
            new_tablet.button);
    }

    fclose(f);
    printf("Данные добавлены в файл %s\n", filename);
}

void load_from_file(const char* name, GT* arr, int size) {
    FILE* f = fopen(name, "r");
    if (!f) {
        printf("Не удалось открыть файл %s\n", name);
        return;
    }

    char buffer[256];
    fgets(buffer, sizeof(buffer), f);
    fgets(buffer, sizeof(buffer), f);

    for (int i = 0; i < size; i++) {
        if (!fgets(buffer, sizeof(buffer), f)) break;

        int result = sscanf(buffer,
            "| %49s | %4s | %4s | %3s | %ld | %f | %2s | %1s | %lf | %1s | %19s | %d |",
            arr[i].proizvod, arr[i].typet, arr[i].matrix, arr[i].format,
            &arr[i].press, &arr[i].permission, arr[i].oc, arr[i].typep,
            &arr[i].width, arr[i].input, arr[i].color, &arr[i].button);

        if (result != 12) {
            printf("Ошибка чтения записи %d из файла\n", i);
            break;
        }
    }

    fclose(f);
    printf("Данные загружены из файла %s\n", name);
}

/*<<<<<<<< MAIN >>>>>>>>>*/

int main() {
    setlocale(LC_ALL, "RUS");
    int size;
    printf("Введите количество графических планшетов: ");
    scanf("%d", &size);
    clear_input_buffer();

    GT* arr = (GT*)malloc(size * sizeof(GT));
    if (!arr) {
        printf("Ошибка выделения памяти!\n");
        return 1;
    }

    int choice;
    char filename[50];

    do {
        puts("\n=== МЕНЮ УПРАВЛЕНИЯ ГРАФИЧЕСКИМИ ПЛАНШЕТАМИ ===");
        puts("1 - Ввод данных планшетов");
        puts("2 - Поиск планшета");
        puts("3 - Сортировка планшетов");
        puts("4 - Изменение данных планшета");
        puts("5 - Сохранение данных в файл");
        puts("6 - Загрузка данных из файла");
        puts("7 - Изменить запись в файле");
        puts("8 - Добавить записи в файл");
        puts("0 - Выход");
        printf("Выберите действие: ");
        scanf("%d", &choice);
        clear_input_buffer(); 

        switch (choice) {
        case 1:
            fill_array(arr, size);
            print_array(arr, size);
            break;

        case 2: {
            int search_choice;
            puts("Поиск по параметру:");
            puts("1 - По разрешению");
            puts("2 - По ширине");
            puts("3 - По разрешению и ширине");
            printf("Выберите параметр поиска: ");
            scanf("%d", &search_choice);
            clear_input_buffer();

            if (search_choice == 1) {
                float target_permis;
                printf("Введите разрешение: ");
                scanf("%f", &target_permis);
                clear_input_buffer();
                search_by_permission(arr, size, target_permis);
            }
            else if (search_choice == 2) {
                double target_wid;
                printf("Введите ширину: ");
                scanf("%lf", &target_wid);
                clear_input_buffer(); 
                search_by_width(arr, size, target_wid);
            }
            else if (search_choice == 3) {
                float target_permis;
                double target_wid;
                printf("Введите разрешение: ");
                scanf("%f", &target_permis);
                clear_input_buffer(); 
                printf("Введите ширину: ");
                scanf("%lf", &target_wid);
                clear_input_buffer(); 
                two_field_search(arr, size, target_permis, target_wid, 1, 1);
            }
            else {
                printf("Неверный пункт меню\n");
            }
            break;
        }

        case 3: {
            int sort_choice;
            puts("Сортировка по полю:");
            puts("1 - По производителю (с учетом регистра)");
            puts("2 - По производителю (без учета регистра)"); 
            puts("3 - По цвету (с учетом регистра)");
            puts("4 - По цвету (без учета регистра)");  
            puts("5 - По разрешению");
            puts("6 - По ширине рабочей области");
            puts("7 - По количеству кнопок");
            puts("8 - По чувствительности");
            printf("Выберите сортировку: ");
            scanf("%d", &sort_choice);
            clear_input_buffer(); 

            switch (sort_choice) {
            case 1: qsort(arr, size, sizeof(GT), compare_proizvod); break;
            case 2: qsort(arr, size, sizeof(GT), compare_proizvod_nocase); break; 
            case 3: qsort(arr, size, sizeof(GT), compare_color); break;
            case 4: qsort(arr, size, sizeof(GT), compare_color_nocase); break;
            case 5: qsort(arr, size, sizeof(GT), compare_permission); break;
            case 6: qsort(arr, size, sizeof(GT), compare_width); break;
            case 7: qsort(arr, size, sizeof(GT), compare_button); break;
            case 8: qsort(arr, size, sizeof(GT), compare_press); break;
            default: printf("Неверный выбор сортировки\n");
            }
            print_array(arr, size);
            break;
        }

        case 4: {
            int index;
            printf("Введите индекс планшета (от 0 до %d): ", size - 1);
            scanf("%d", &index);
            clear_input_buffer(); 
            modify_record(arr, index, size);
            print_array(arr, size);
            break;
        }

        case 5:
            printf("Введите имя файла для сохранения: ");
            scanf("%49s", filename);
            clear_input_buffer(); 
            save_to_file(filename, arr, size);
            break;

        case 6:
            printf("Введите имя файла для загрузки: ");
            scanf("%49s", filename);
            clear_input_buffer(); 
            load_from_file(filename, arr, size);
            print_array(arr, size);
            break;

        case 7: {
            printf("Введите имя файла: ");
            scanf("%49s", filename);
            clear_input_buffer(); 
            int index;
            printf("Введите индекс записи для изменения (от 0): ");
            scanf("%d", &index);
            clear_input_buffer(); 
            modify_record_in_file(filename, index);
            break;
        }

        case 8: {
            printf("Введите имя файла: ");
            scanf("%49s", filename);
            clear_input_buffer(); 
            int new_count;
            printf("Сколько новых планшетов добавить: ");
            scanf("%d", &new_count);
            clear_input_buffer(); 
            add_records_to_file(filename, new_count);
            break;
        }

        default:
            if (choice != 0) {
                printf("Неверный выбор. Попробуйте снова.\n");
            }
        }

    } while (choice != 0);

    free(arr);
    printf("Программа завершена.\n");
    return 0;
}