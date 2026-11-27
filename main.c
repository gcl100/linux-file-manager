#include <sys/types.h>
#include <sys/stat.h>
#include <time.h>
#include <stdio.h>
#include <fcntl.h>    // open() 的声明在这儿
#include <unistd.h>   // close() 的声明在这儿
#include <time.h>
#include <dirent.h>
#include <string.h>

int main(void)
{
while(1)
{
    printf("========== Linux 文件管理系统 ==========\n");
    printf("1. 创建文件\n");
    printf("2. 删除文件\n");
    printf("3. 查看文件信息\n");
    printf("4. 遍历目录\n");
    printf("5. 搜索文件\n");
    printf("6. 退出程序\n");
    printf("请选择功能：");
    int choice;
    char filename[128];
    int fd;

        if (scanf("%d", &choice) != 1) {
        printf("输入无效，请输入数字\n");
        while (getchar() != '\n');
        continue;
    }


    if (choice == 1) {
        printf("请输入要创建的文件名：");
        scanf("%s", filename);

        fd = open(filename, O_CREAT | O_WRONLY, 0644);
        if (fd < 0) {
            printf("创建失败\n");
        } else {
            printf("创建成功，文件描述符 = %d\n", fd);
            close(fd);
        }
    }
    else if (choice == 2) {
        printf("请输入要删除的文件名：");
        scanf("%s", filename);

        if (unlink(filename) == 0) {
            printf("删除成功\n");
        } else {
            printf("删除失败\n");
        }
    }
        else if (choice == 3) {
        struct stat st;

        printf("请输入要查看的文件名：");
        scanf("%s", filename);

        if (stat(filename, &st) == 0) {
            printf("文件大小：%ld 字节\n", st.st_size);
            printf("权限：%o\n", st.st_mode & 0777);
            printf("修改时间：%s", ctime(&st.st_mtime));
        } else {
            printf("查看失败\n");
        }
    }
    else if (choice == 4) {
        DIR *dir;
        struct dirent *entry;

        dir = opendir(".");
        if (dir == NULL) {
            printf("打开目录失败\n");
        } else {
            printf("当前目录下的文件：\n");
            while ((entry = readdir(dir)) != NULL) {
                printf("%s\n", entry->d_name);
            }
            closedir(dir);
        }
    }
    else if (choice == 5) {
        char keyword[128];

        printf("请输入要搜索的关键字：");
        scanf("%s", keyword);

        DIR *dir;
        struct dirent *entry;

        dir = opendir(".");
        if (dir == NULL) {
            printf("打开目录失败\n");
        } else {
            printf("搜索结果：\n");
            while ((entry = readdir(dir)) != NULL) {
                if (strstr(entry->d_name, keyword) != NULL) {
                    printf("%s\n", entry->d_name);
                }
            }
            closedir(dir);
        }
    }

else if(choice == 6)
 {
	break;
 }
}
    return 0;
}

