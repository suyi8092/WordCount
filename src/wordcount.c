#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

// 统计字符数
int count_characters(FILE *file) {
    int count = 0;
    int ch;
    
    while ((ch = fgetc(file)) != EOF) {
        count++;
    }
    
    return count;
}

// 统计单词数
int count_words(FILE *file) {
    int count = 0;
    int ch;
    int in_word = 0;
    
    while ((ch = fgetc(file)) != EOF) {
        // 空格、逗号、制表符、换行符都作为单词分隔符
        if (ch == ' ' || ch == ',' || ch == '\t' || ch == '\n') {
            in_word = 0;
        } else if (!in_word) {
            in_word = 1;
            count++;
        }
    }
    
    return count;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s [-c | -w] filename\n", argv[0]);
        return 1;
    }
    
    char *parameter = argv[1];
    char *filename = argv[2];
    
    // 打开文件
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Cannot open file %s\n", filename);
        return 1;
    }
    
    // 根据参数执行相应统计
    if (strcmp(parameter, "-c") == 0) {
        int count = count_characters(file);
        printf("字符数：%d\n", count);
    } else if (strcmp(parameter, "-w") == 0) {
        int count = count_words(file);
        printf("单词数：%d\n", count);
    } else {
        printf("Error: Invalid parameter. Use -c or -w\n");
        fclose(file);
        return 1;
    }
    
    fclose(file);
    return 0;
}
