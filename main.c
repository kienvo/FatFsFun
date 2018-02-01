
#include <string.h>
#include <stdio.h>
#include <conio.h>
#include "FatFs.h"

void removeCharInLoc(char *str, int location)
{
	int lenStr = strlen(str);
	for (int i = 0; i < lenStr; i++)
	{
		if (i >= location)
			str[i] = 0;
	}
}

void CommandlineInterface();
void MenuInterface(int argc, char *argv);
int main(int argc, char *argv[])
{

	//CommandlineInterface(argc,argv[1]);
	MenuInterface(argc, argv[1]);

	printf(" \n");
	clrscr();
}

void CommandlineInterface(int argc, char *argv)
{
	BootSectorFAT fat16;
	MainEntry dir_present;
	FILE * file_in;
	if (argc > 1)
		file_in = fopen(argv, "rb");
	else
		//SD_Card_image = fopen("codeandlife.img", "rb");
		file_in = fopen("fat16.bin", "rb");
	//file_in = fopen("microsd2g.bin", "rb");
	if (file_in == NULL)
	{
		if (argc > 1) printf("%s is not existing.\n", argv);
		else printf("microsd2g.bin is not existing.\n");
		return;
	}
	char path[100] = "\\";
	char path_add[50];
	char path_old[50][50], count_path_old;
	int i = 0;

	dir_present = FAT16_init(file_in, &fat16);
	while (1)
	{
	continue_l:
		if (argc > 1)
			printf("%s%s>", argv, path);
		else
			printf("%s%s>", "microsd2g.bin", path);
		fflush(stdin);
		gets(path_add);
		strupr(path_add);
		if (strstr(path_add, "\u0020") != NULL)
		{
			printf("Too few argrument.\n");
			continue;
		}
		if (strstr(path_add, "LS") && strlen(path_add) == 2)
		{
			print_ls_dir_contents(NONDETAIL, "         ",
				file_in, &fat16, &dir_present);
			continue;
		}
		if (strstr(path_add, "DIR") && strlen(path_add) == 3)
		{
			print_ls_dir_contents(DETAIL, "         ",
				file_in, &fat16, &dir_present);
			continue;
		}
		if (strstr(path_add, "..") != NULL && strlen(path_add) == 2)
		{
			DIR_OPEN_DEBUG ret = dir_open(file_in, &fat16, &dir_present, &dir_present, "..");
			if (ret == DIR_OPEN_ERROR)
			{
				printf("Directory open error.\n");
				continue;
			}
			else if (ret == DIR_NOT_EXISTING)
			{
				printf("Directory not existing.\n");
				continue;
			}
			removeCharInLoc(path, strlen(path) - strlen(path_old[count_path_old]) - 1);
			count_path_old--;
			continue;
		}
		if (strstr(path_add, "EXIT") != NULL&&strlen(path_add) == 4)break;

		if (dir_open(file_in, &fat16, &dir_present, &dir_present, path_add) != DIR_OPEN_SUCCESSLY)
		{
			DIR_OPEN_DEBUG ret = file_open(file_in, stdout, &fat16, &dir_present, path_add);

			if (ret == DIR_OPEN_ERROR)
			{
				printf("Directory or file open error.\n");
				continue;
			}
			else if (ret == DIR_NOT_EXISTING)
			{
				printf("Directory or file not existing.\n");
				continue;
			}
			continue;
		}
		strcat(path, "\\");
		strcat(path, path_add);
		count_path_old++;
		strcpy(path_old[count_path_old], path_add);
	}
	fclose(file_in);
}
void MenuInterface(int argc, char *argv)
{
	FILE * file_in, *lst_entry;
	if (argc == 1)
		//argv = "codeandlife.img";
		//argv = "microsd2g.bin";
		argv = "FAT16.bin";

	file_in = fopen(argv, "rb");
	if (file_in == NULL)
	{
		if (argc > 1) printf("%s is not existing.\n", argv);
		else printf("microsd2g.bin is not existing.\n");
		return;
	}
	BootSectorFAT fat16;
	MainEntry dir_present = FAT16_init(file_in, &fat16),
		entry_buffer;
	_getch();
	clrscr();
	int16_t select = 0;
	uint16_t number_dir = 0;
	int key;
	BOOL carry = TRUE;
	hide_cursor();
	lst_entry = tmpfile();

	while (1)
	{
		set_color(BLACK, BTIGHT_WHITE);
		gotoxy(32, 0);
		printf("    File %s    ", argv);
		set_color(WHITE, BLACK);

		number_dir = put_ls_dir_contents(file_in, lst_entry, &fat16, &dir_present);
		fseek(lst_entry, 0, SEEK_SET);
		for (uint16_t i = 0; i < number_dir; i++)
		{
			fread(&entry_buffer, sizeof(MainEntry), 1, lst_entry);
			if (select == i)
			{
				gotoxy(5, 2 + i);
				set_color(LIGHT_GREEN, LIGHT_RED);
				printf_entry_info_detail(FALSE, "", &entry_buffer);
				set_color(WHITE, BLACK);
			}
			if ((select - 1) == i || (select + 1) == i)
			{
				gotoxy(5, 2 + i);
				set_color(WHITE, BLACK);
				printf_entry_info_detail(FALSE, "", &entry_buffer);
			}
			if (carry == TRUE && select != i)
			{
				gotoxy(5, 2 + i);
				set_color(WHITE, BLACK);
				printf_entry_info_detail(FALSE, "", &entry_buffer);
			}
		}
		if (carry == TRUE)
		{
			carry = FALSE;
			gotoxy(0, 0);
		}
		key = _getch();
		//gotoxy(0, 12);
		//printf("key: %d  ", key);
		if (key == 13)
		{
			fseek(lst_entry, select * sizeof(MainEntry), SEEK_SET);
			fread(&entry_buffer, sizeof(MainEntry), 1, lst_entry);
			if (entry_buffer.file_properties.Directory)
				dir_present = entry_buffer;
			if (entry_buffer.file_properties.Archive)
			{
				clrscr();
				put_file(file_in, stdout, &fat16, &entry_buffer);
				_getch();
				clrscr();
				carry = TRUE;
				hide_cursor();
				continue;
			}

			fclose(lst_entry);
			select = 0;
			carry = TRUE;
			clrscr();
			lst_entry = tmpfile();
			continue;
		}
		if (key == 27)
		{
			show_cursor(10);
			return;
		}
		if (key == 72)
			if (--select < 0)
			{
				select = number_dir - 1;

				fseek(lst_entry, 0, SEEK_SET);
				fread(&entry_buffer, sizeof(MainEntry), 1, lst_entry);
				gotoxy(5, 2);
				set_color(WHITE, BLACK);
				printf_entry_info_detail(FALSE, "", &entry_buffer);
			}
		if (key == 80)
			if (++select > number_dir - 1)
			{
				select = 0;

				fseek(lst_entry, (number_dir - 1)*sizeof(MainEntry), SEEK_SET);
				fread(&entry_buffer, sizeof(MainEntry), 1, lst_entry);
				gotoxy(5, 2 + number_dir - 1);
				set_color(WHITE, BLACK);
				printf_entry_info_detail(FALSE, "", &entry_buffer);
			}
	}
	fclose(lst_entry);
	fclose(file_in);
}