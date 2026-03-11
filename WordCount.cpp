#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// 统计字符数：包括空格、制表符、换行符
int countChar(FILE *fp) {
    int count = 0;
    char ch;
    // 逐字符读取，直到文件结束
    while ((ch = fgetc(fp)) != EOF) {
        count++;
    }
    rewind(fp); // 文件指针回到开头，供后续其他统计使用
    return count;
}

// 统计单词数：空格/逗号分割，任意分割符分隔均算一个单词
int countWord(FILE *fp) {
    int count = 0;
    char ch;
    int isInWord = 0; // 标记是否在单词中，0=否，1=是
    // 逐字符读取
    while ((ch = fgetc(fp)) != EOF) {
        // 判断是否为分隔符（空格、制表符、换行符、逗号）
        if (ch == ' ' || ch == '\t' || ch == '\n' || ch == ',') {
            isInWord = 0;
        } else if (!isInWord) {
            // 非分隔符且不在单词中，说明是新单词开始
            isInWord = 1;
            count++;
        }
    }
    rewind(fp);
    return count;
}

int main(int argc, char *argv[]) {
    // 校验命令行参数个数：必须为3（程序名、参数、文件名）
    if (argc != 3) {
        printf("输入格式错误！正确格式：程序名 -c/-w 文本文件名\n");
        printf("示例：WordCount.exe -c input.txt\n");
        return 1;
    }

    // 打开文件：只读模式，文件不存在则提示错误
    FILE *fp = fopen(argv[2], "r");
    if (fp == NULL) {
        printf("错误：文件%s不存在或无法打开！\n", argv[2]);
        return 1;
    }

    // 根据参数执行对应统计
    if (strcmp(argv[1], "-c") == 0) {
        int cNum = countChar(fp);
        printf("字符数：%d\n", cNum);
    } else if (strcmp(argv[1], "-w") == 0) {
        int wNum = countWord(fp);
        printf("单词数：%d\n", wNum);
    } else {
        printf("参数错误！仅支持-c（统计字符）和-w（统计单词）\n");
        fclose(fp);
        return 1;
    }

    // 关闭文件，释放资源
    fclose(fp);
    return 0;
}
