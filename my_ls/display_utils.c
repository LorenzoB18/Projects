/*
** EPITECH PROJECT, 2026
** my_ls
** File description:
** Display utilities
*/

#include "my_ls.h"
#include <sys/stat.h>
#include <pwd.h>
#include <grp.h>
#include <time.h>

void write_number(unsigned long long number)
{
    char digits[20];
    int i = 0;

    if (number == 0) {
        write(1, "0", 1);
        return;
    }
    while (number > 0) {
        digits[i] = number % 10 + '0';
        number /= 10;
        i++;
    }
    while (i > 0) {
        i--;
        write(1, &digits[i], 1);
    }
}

static void set_user_permissions(char *mode, struct stat *info)
{
    if (info->st_mode & S_IRUSR)
        mode[1] = 'r';
    if (info->st_mode & S_IWUSR)
        mode[2] = 'w';
    if (info->st_mode & S_IXUSR)
        mode[3] = 'x';
}

static void set_group_permissions(char *mode, struct stat *info)
{
    if (info->st_mode & S_IRGRP)
        mode[4] = 'r';
    if (info->st_mode & S_IWGRP)
        mode[5] = 'w';
    if (info->st_mode & S_IXGRP)
        mode[6] = 'x';
}

static void set_other_permissions(char *mode, struct stat *info)
{
    if (info->st_mode & S_IROTH)
        mode[7] = 'r';
    if (info->st_mode & S_IWOTH)
        mode[8] = 'w';
    if (info->st_mode & S_IXOTH)
        mode[9] = 'x';
}

static void print_permissions(struct stat *info)
{
    char mode[11] = "----------";

    if (S_ISDIR(info->st_mode))
        mode[0] = 'd';
    set_user_permissions(mode, info);
    set_group_permissions(mode, info);
    set_other_permissions(mode, info);
    write(1, mode, 10);
    write(1, " ", 1);
}

static void print_long_owner(struct stat *info)
{
    struct passwd *user = getpwuid(info->st_uid);
    struct group *group = getgrgid(info->st_gid);

    write_number((unsigned long long)info->st_nlink);
    write(1, " ", 1);
    write_text(user != NULL ? user->pw_name : "?");
    write(1, " ", 1);
    write_text(group != NULL ? group->gr_name : "?");
    write(1, " ", 1);
}

static void print_long_tail(struct stat *info, char *date, char *name)
{
    write_number((unsigned long long)info->st_size);
    write(1, " ", 1);
    if (date != NULL)
        write(1, date + 4, 12);
    write(1, " ", 1);
    write_text(name);
    write(1, "\n", 1);
}

void print_long(char *full_path, char *name)
{
    struct stat info;
    char *date;

    if (stat(full_path, &info) == -1)
        return;
    date = ctime(&info.st_mtime);
    print_permissions(&info);
    print_long_owner(&info);
    print_long_tail(&info, date, name);
}

void make_path(char *full_path, char *directory, char *name)
{
    int i = 0;
    int j = 0;

    while (directory[i] != '\0') {
        full_path[i] = directory[i];
        i++;
    }
    if (i > 0 && full_path[i - 1] != '/') {
        full_path[i] = '/';
        i++;
    }
    while (name[j] != '\0') {
        full_path[i] = name[j];
        i++;
        j++;
    }
    full_path[i] = '\0';
}

void print_entry(char *directory, char *name, options_t *options)
{
    char full_path[4096];

    if (!options->show_all && name[0] == '.')
        return;
    make_path(full_path, directory, name);
    if (options->show_l)
        print_long(full_path, name);
    else {
        write_text(name);
        write(1, "  ", 2);
    }
}
