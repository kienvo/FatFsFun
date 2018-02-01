#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <conio.h>
#include <Windows.h>
#include "console.h"

#pragma pack(1)
typedef  struct
{
	uint8_t first_byte;
	uint8_t start_CHS_addr[3];
	uint8_t partition_type;
	uint8_t end_CHS_addr[3];
	uint32_t LBA_addr;
	uint32_t partition_size;
} PartitionTable;

typedef struct
{
	/*3*/	uint8_t jump_code[3];
	/*8*/	uint8_t OEM_code[8];
	/*2*/	uint16_t sector_size;
	/*1*/	uint8_t sectors_on_cluster;		// NOTE
	/*2*/	uint16_t reserved_sectors;// NOTE
	/*1*/	uint8_t number_of_FAT;		// NOTE
	/*2*/	uint16_t root_dir_entries;	// NOTE
	/*2*/	uint16_t total_sector_short;		// NOTE
	/*1*/	uint8_t media_descriptor;
	/*2*/	uint16_t FAT_size;	// NOTE
	/*2*/	uint16_t track;
	/*2*/	uint16_t side;
	/*4*/	uint32_t hidden_sector; // NOTE
	/*4*/	uint32_t total_sector_long; // NOTE
	/*1*/	uint8_t physical_vol;
	/*1*/	uint8_t resever;
	/*1*/	uint8_t OS_signature;
	/*4*/	uint32_t vol_id;
	/*B*/	uint8_t volume_label[11];
	/*8*/	uint8_t fat_type[8];
} BootSectorFAT;

typedef struct
{
	uint8_t ReadOnly : 1;
	uint8_t Hidden : 1;
	uint8_t System : 1;
	uint8_t volLabel : 1;
	uint8_t Directory : 1;
	uint8_t Archive : 1;
	uint8_t nc2 : 1;
	uint8_t nc1 : 1;
} fileProperties_t;

typedef struct
{
	uint8_t file_name[8];
	uint8_t formatName[3];
	fileProperties_t file_properties;
	uint8_t reserved;
	uint8_t Time_Create[3];
	uint16_t Date_Create;
	uint16_t Date_Access;
	uint16_t cluster_begin_high;
	uint16_t modify_time;
	uint16_t modify_date;
	uint16_t cluster_begin_low;
	uint32_t file_size;
}MainEntry;

void printf_partition_info(PartitionTable * partition);

void printf_entry_info_detail(BOOL default_color, char * char_before_info, MainEntry *entry);

void printf_entry_name(BOOL default_color, char * char_before_info, MainEntry *entry);

void printf_fat_info(BootSectorFAT * fat16);

typedef enum {
	READ_FILE_SUCCESSLY = 0,
	READ_FILE_ERROR = -1,
	FILE_NOT_EXISTING = 1,
}FILE_OPEN_DEBUG;
FILE_OPEN_DEBUG put_file
(
	FILE * file_in,
	FILE * file_out,
	BootSectorFAT *fat16,
	MainEntry *entry_file2print
);

FILE_OPEN_DEBUG file_open
(
	FILE *file_in,
	FILE * file_out,
	BootSectorFAT *fat16,
	MainEntry *dir_present,
	const char * file_dos_name	// file name like DOS format
);

typedef enum {
	DIR_OPEN_SUCCESSLY = 0,
	DIR_OPEN_ERROR = -1,
	DIR_NOT_EXISTING = 1,
}DIR_OPEN_DEBUG;

typedef enum {
	NONDETAIL = 0,
	DETAIL,
}LIST_DETAIL;

/*
* dir_name: directory name to open
*
* IF(directory_present == root directory)directory_present = NULL
*/
DIR_OPEN_DEBUG dir_open
(
	FILE *file_in, BootSectorFAT * fat16,
	MainEntry * directory_present,
	MainEntry * directory_to_open,
	char * dir_name_to_open_p
);

void print_ls_dir_contents
(
	LIST_DETAIL detail,
	char * char_before_info,
	FILE * file_in,
	BootSectorFAT * fat16,
	MainEntry * dir // = NULL if that is root dir
);

// return number of dir in entries
uint16_t  put_ls_dir_contents
(
	FILE * file_in,
	FILE * file_out,
	BootSectorFAT * fat16,
	MainEntry * dir
);

MainEntry FAT16_init(FILE * file_in, BootSectorFAT *fat16);
