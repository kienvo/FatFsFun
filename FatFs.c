
#include "FatFs.h"
//#pragma pack(push)
#pragma pack(1)
//uint8_t check_FloppyFormat(FILE * file);

void printf_partition_info(PartitionTable * partition)
{
	printf("\tStart CHS-address :\t 0x%02x%02x%02x \n", \
		partition->start_CHS_addr[2], partition->start_CHS_addr[1], \
		partition->start_CHS_addr[0]);
	printf("\tPartition type : \t 0x%02x \n", partition->partition_type);
	printf("\tEnd CH S-address :\t 0x%02x%02x%02x \n", partition->end_CHS_addr[2], \
		partition->end_CHS_addr[1], partition->end_CHS_addr[0]);

	set_color(BTIGHT_WHITE, BLACK);
	printf("\tLBA-address :	 ");
	set_color(LIGHT_YELLOW, BLACK);
	printf("\t 0x%08x \n", partition->LBA_addr);
	set_color(WHITE, BLACK);

	printf("\tPartition size :\t %d sector  \n\n", partition->partition_size);
}

void printf_entry_info_detail(BOOL default_color,char * char_before_info, MainEntry *entry)
{
	if(default_color)set_color(LIGHT_GREEN, BLACK);
	uint8_t i, j, c = 0;
	if (entry->file_name[0] == 0) return;
	if (entry->file_name[0] == 0xE5)
	{
		for (i = 0; i < strlen(char_before_info); i++)
			putchar(char_before_info[i]);
		printf("File delected !\n");
		return;
	}
	for (uint8_t i = 0; i < 8; i++)
		if (entry->file_name[i] < 32 || entry->file_name[i]>127)
			return;

	for (i = 0; i < strlen(char_before_info); i++)
		putchar(char_before_info[i]);
	printf
	(
		"%02d/%02d/%02d %02d:%02d:%02d ",
		entry->modify_date & 0x1F,
		(entry->modify_date >> 5) & 0x0F,
		1980 + (entry->modify_date >> 9),

		(entry->modify_time >> 11) & 0x1F,
		(entry->modify_time >> 5) & 0x3F,
		(entry->modify_time) & 0x1F
	);
	if (entry->file_properties.Directory)
	{
		printf(" ");
		if (default_color)set_color(LIGHT_RED, BLACK);
		printf("<DIR>");
		if (default_color)set_color(WHITE, BLACK);
		printf("          ");
	}
	if (default_color)set_color(LIGHT_GREEN, BLACK);
	if (entry->file_properties.Archive)
		printf(" %14d ", entry->file_size);
	for (i = 0; i < 8; i++)
	{
		if (entry->file_name[i] == ' ')
		{
			if (!entry->file_properties.Directory)
				putchar('.');
			c = 1;
			break;
		}
		putchar(entry->file_name[i]);
	}
	if (entry->file_properties.Archive)
	{
		if (!c)putchar('.');
		for (j = 0; j < 3; j++)
			putchar(entry->formatName[j]);
	}
	for (; i < 8; i++) putchar(' ');
	if (entry->file_properties.Directory)printf("    ");
	printf("   Start: [%02x]", entry->cluster_begin_low);
	if (entry->file_properties.Hidden)
		printf("[Hidden]   ");
	else if (entry->file_properties.ReadOnly)
		printf("[ReadOnly] ");
	else if (entry->file_properties.System)
		printf("[System]   ");
	if (default_color)set_color(WHITE, BLACK);
	printf("\n");
}

void printf_entry_name(BOOL default_color,char * char_before_info, MainEntry *entry)
{
	if (default_color)set_color(LIGHT_BLUE, BLACK);
	uint8_t i, j, c = 0;
	if (entry->file_name[0] == 0) return;
	if (entry->file_name[0] == 0xE5) return;
	for (i = 0; i < 8; i++)
		if (entry->file_name[i] < 32 || entry->file_name[i]>127)
			return;

	for (i = 0; i < strlen(char_before_info); i++)
		putchar(char_before_info[i]);

	for (i = 0; i < 8; i++)
	{
		if (entry->file_name[i] == ' ')
		{
			if (!entry->file_properties.Directory)
				putchar('.');
			c = 1;
			break;
		}
		putchar(entry->file_name[i]);
	}

	if (entry->file_properties.Archive)
	{
		if (!c)putchar('.');
		for (j = 0; j < 3; j++)
			putchar(entry->formatName[j]);
	}
	for (; i < 8; i++) putchar(' ');

	if (entry->file_properties.Directory)
	{
		printf("             ");
		if (default_color)set_color(LIGHT_RED, BLACK);
		printf("<DIR>");
		if (default_color)set_color(WHITE, BLACK);
	}
	if (entry->file_properties.Archive)
		printf(" %14d ", entry->file_size);
	if (default_color)set_color(WHITE, BLACK);

	printf("\n");
}

void printf_fat_info(BootSectorFAT * fat16)
{
	printf("\tJump code            0x%02X%02X%02X\n", fat16->jump_code[0], \
		fat16->jump_code[1], fat16->jump_code[2]);
	printf("\tOEM Code             [%.8s]\n", fat16->OEM_code);

	set_color(BTIGHT_WHITE, BLACK);
	printf("\tByte on sector       ");
	set_color(LIGHT_YELLOW, BLACK);
	printf("%d\n", fat16->sector_size);
	set_color(WHITE, BLACK);

	set_color(BTIGHT_WHITE, BLACK);
	printf("\tSector on cluster    ");
	set_color(LIGHT_YELLOW, BLACK);
	printf("%d\n", fat16->sectors_on_cluster);		// NOTE
	set_color(WHITE, BLACK);

	set_color(BTIGHT_WHITE, BLACK);
	printf("\tReserved sector      ");
	set_color(LIGHT_YELLOW, BLACK);
	printf("%d\n", fat16->reserved_sectors);// NOTE
	set_color(WHITE, BLACK);

	set_color(BTIGHT_WHITE, BLACK);
	printf("\tNumber of FatTable   ");
	set_color(LIGHT_YELLOW, BLACK);
	printf("%d\n", fat16->number_of_FAT);		// NOTE
	set_color(WHITE, BLACK);

	set_color(BTIGHT_WHITE, BLACK);
	printf("\tRoot dir entries     ");
	set_color(LIGHT_YELLOW, BLACK);
	printf("%d\n", fat16->root_dir_entries);	// NOTE
	set_color(WHITE, BLACK);

	set_color(BTIGHT_WHITE, BLACK);
	printf("\tTotal sector (short)  ");
	set_color(LIGHT_YELLOW, BLACK);
	printf("%d\n", fat16->total_sector_short); // NOTE
	set_color(WHITE, BLACK);

	printf("\tMedia descriptor     %02x\n", fat16->media_descriptor);

	set_color(BTIGHT_WHITE, BLACK);
	printf("\tFAT-table size       ");
	set_color(LIGHT_YELLOW, BLACK);
	printf("%d\n", fat16->FAT_size);	// NOTE
	set_color(WHITE, BLACK);

	printf("\tSector of track      0x%02X\n", fat16->track);
	printf("\tSector of side       0x%02X\n", fat16->side);

	set_color(BTIGHT_WHITE, BLACK);
	printf("\tHidden Sector        ");
	set_color(LIGHT_YELLOW, BLACK);
	printf("%d\n", fat16->hidden_sector); // NOTE
	set_color(WHITE, BLACK);


	set_color(BTIGHT_WHITE, BLACK);
	printf("\tTotal sector (long)  ");
	set_color(LIGHT_YELLOW, BLACK);
	printf("%d\n", fat16->total_sector_long); // NOTE
	set_color(WHITE, BLACK);

	printf("\tPhysical vol         0x%02X\n", fat16->physical_vol);
	printf("\tResever              0x%02X\n", fat16->resever);
	printf("\tOS signature         0x%02X\n", fat16->OS_signature);
	printf("\tVol_id               0x%08X\n", fat16->vol_id);
	printf("\tVolume label         %.11s\n", fat16->volume_label);
	printf("\tFat type             %.8s\n\n", fat16->fat_type);
}

FILE_OPEN_DEBUG put_file
(
	FILE * file_in,
	FILE * file_out,
	BootSectorFAT *fat16,
	MainEntry *entry_file2print
)
{
	uint32_t sector_fatZone_start = fat16->reserved_sectors + fat16->hidden_sector;
	uint32_t sector_dataZone_start = sector_fatZone_start +
		fat16->number_of_FAT * fat16->FAT_size + 32;
	uint32_t sector_cluster_size = fat16->sectors_on_cluster;
	uint16_t cluster_content = entry_file2print->cluster_begin_low;
	uint32_t byte_file_size = entry_file2print->file_size;
	uint16_t byte_sector_size = fat16->sector_size;
	if (
		!sector_fatZone_start ||
		!sector_dataZone_start ||
		!sector_cluster_size ||
		!cluster_content ||
		!byte_file_size ||
		!byte_sector_size ||
		entry_file2print->file_properties.Directory
		) return READ_FILE_ERROR;
	int
		byte_file_extant = byte_file_size,
		byte_cluster_extant = sector_cluster_size * byte_sector_size;
	fseek
	(
		file_in,
		byte_sector_size * (
			sector_dataZone_start +
			sector_cluster_size*(cluster_content - 2)
			),
		SEEK_SET
	);
#ifdef _DEBUG
	set_color(LIGHT_RED, BLACK);
	printf("\tbyte_sector_size: %d\n \
		\tsector_dataZone_start: %d\n \
		\tsector_cluster_size: %d\n \
		\tcluster_content: %d\n",
		byte_sector_size, sector_dataZone_start, sector_cluster_size, cluster_content
	);
	set_color(WHITE, BLACK);
#endif
	char buffer;
	while (byte_file_extant > 0 && cluster_content != 0xffff)
	{
		uint32_t bytes_to_read =
			(byte_file_extant <= sizeof(buffer)) ?
			byte_file_extant : sizeof(buffer);

		uint32_t bytes_read = fread(&buffer, 1, bytes_to_read, file_in);
		set_color(CYAN, BLACK);
		//printf("%.32s", buffer);
		putc(buffer, file_out);
		set_color(WHITE, BLACK);
#ifdef _DEBUG
		set_color(LIGHT_RED, BLACK);
		printf("\t_DEBUG%d %d\n", byte_file_extant, cluster_content);
		set_color(WHITE, BLACK);
#endif
		//fwrite(&buffer, 1, bytes_read, file_out);

		byte_file_extant -= bytes_read;
		byte_cluster_extant -= bytes_read;

		if (byte_cluster_extant == 0)
		{
			fseek
			(
				file_in,
				byte_sector_size * sector_fatZone_start +
				+cluster_content * 2, //cluster_content = 1word 
				SEEK_SET
			);
			fread(&cluster_content, 1, sizeof(cluster_content), file_in);
			fseek
			(
				file_in,
				byte_sector_size * (
					sector_dataZone_start +
					sector_cluster_size*(cluster_content - 2)
					),
				SEEK_SET
			);
			byte_cluster_extant = sector_cluster_size * byte_sector_size;
#ifdef _DEBUG
			set_color(LIGHT_RED, BLACK);
			printf("\nEnd of cluster %d\n", cluster_content);
			set_color(WHITE, BLACK);
#endif
		}
	}
}

FILE_OPEN_DEBUG file_open
(
	FILE *file_in,
	FILE * file_out,
	BootSectorFAT *fat16,
	MainEntry *dir_present,
	const char * file_dos_name	// file name like DOS format
)
{
	if (strlen(file_dos_name) > 12)
		return READ_FILE_ERROR;
	char file_name[12];
#ifdef _DEBUG
	set_color(LIGHT_RED, BLACK);
	printf("\tfile dos name: %.12s\n", file_dos_name);
	set_color(WHITE, BLACK);
#endif
	uint8_t space = 0;
	uint8_t i;
	for (i = 0; i < strlen(file_dos_name); i++)
	{
		if (file_dos_name[i] == '.'&&strlen(file_dos_name) < 12)
		{
			for (space = 0; space < (8 - i); space++)
				file_name[space + i] = 32;
			space--;
			continue;
		}
		if (file_dos_name[i] == '.' && strlen(file_dos_name) == 12)
		{
			for (space = 0; space < 3; space++)
				file_name[space + i] = file_dos_name[i + space + 1];
			break;
		}
		file_name[i + space] = file_dos_name[i];
	}
	for (; i < 11 && !space; i++)file_name[i] = 32;
	file_name[11] = 0;
	strupr(file_name);
#ifdef _DEBUG
	set_color(LIGHT_RED, BLACK);
	printf("\tfile name: %.11s\n", file_name);
	set_color(WHITE, BLACK);
#endif
	MainEntry file_buffer;
	uint32_t byte_cluster_extant = fat16->root_dir_entries * 32;
	uint32_t sector_fatZone_start = fat16->hidden_sector + fat16->reserved_sectors;
	if (dir_present->cluster_begin_low == 0) // Root Dir ?
	{
		fseek
		(
			file_in,
			(sector_fatZone_start + fat16->number_of_FAT * fat16->FAT_size)
			* fat16->sector_size,
			SEEK_SET
		);
	}
	else
	{
		uint32_t sector_dataZone_start = fat16->hidden_sector + fat16->reserved_sectors + fat16->number_of_FAT*fat16->FAT_size + 32;
		uint32_t sector_cluster_size = fat16->sectors_on_cluster;
		uint16_t cluster_content = dir_present->cluster_begin_low;
		byte_cluster_extant = sector_cluster_size * fat16->sector_size;
		fseek
		(
			file_in,
			fat16->sector_size * (
				sector_dataZone_start +
				sector_cluster_size*(cluster_content - 2)
				),
			SEEK_SET
		);
	}
	while (byte_cluster_extant > 0)
	{
		uint32_t bytes_read = fread(&file_buffer, 1, sizeof(MainEntry), file_in);

		if (
			file_buffer.file_name[0] == file_name[0] &&
			file_buffer.file_name[1] == file_name[1] &&
			file_buffer.file_name[2] == file_name[2] &&
			file_buffer.file_name[3] == file_name[3] &&
			file_buffer.file_name[4] == file_name[4] &&
			file_buffer.file_name[5] == file_name[5] &&
			file_buffer.file_name[6] == file_name[6] &&
			file_buffer.file_name[7] == file_name[7] &&

			file_buffer.formatName[0] == file_name[8] &&
			file_buffer.formatName[1] == file_name[9] &&
			file_buffer.formatName[2] == file_name[10]
			)
		{
			if (file_buffer.file_properties.Directory)
			{
#ifdef _DEBUG
				set_color(LIGHT_RED, BLACK);
				printf("\topen [%.8s] file error\n", file_name);
				set_color(WHITE, BLACK);
#endif
				return READ_FILE_ERROR;
			}
			else
			{
				printf_entry_info_detail(TRUE,"", &file_buffer);
				put_file(file_in, file_out, fat16, &file_buffer);
				printf("\n");
#ifdef _DEBUG
				set_color(LIGHT_RED, BLACK);
				printf("\topen [%.8s] file successly\n", file_name);
				set_color(WHITE, BLACK);
#endif
				return READ_FILE_SUCCESSLY;
			}
		}
		byte_cluster_extant -= bytes_read;
#ifdef _DEBUG
		set_color(LIGHT_RED, BLACK);
		printf("\t(file_open) Cluster extant %d, Bytes_to_read %d.\n", byte_cluster_extant, bytes_read);
		set_color(WHITE, BLACK);
#endif
	}
	dir_present = NULL;
#ifdef _DEBUG
	set_color(LIGHT_RED, BLACK);
	printf("\t[%.8s] file not existing\n", file_name);
	set_color(WHITE, BLACK);
#endif
	return FILE_NOT_EXISTING;
}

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
)
{
	uint8_t i;
	if (strlen(dir_name_to_open_p) > 8)return DIR_OPEN_ERROR;
	char dir_name_to_open[9];
	for (i = 0; i < strlen(dir_name_to_open_p); i++)
		if (dir_name_to_open_p[i] < 32 || dir_name_to_open_p[i] >= 127) dir_name_to_open[i] = 32;
		else dir_name_to_open[i] = dir_name_to_open_p[i];
		for (; i < 8; i++) dir_name_to_open[i] = 32;
		dir_name_to_open[8] = 0;
		if (strstr(dir_name_to_open, "..") == NULL)
			strupr(dir_name_to_open);
#ifdef _DEBUG
		printf("(dir_open) dir_name_to_open_p: %.8s\n", dir_name_to_open_p);
		printf("(dir_open) dir_name_to_open: %.8s\n", dir_name_to_open);
#endif 
		MainEntry directory_buffer;
		uint32_t byte_cluster_extant = fat16->root_dir_entries * 32;
		uint32_t sector_fatZone_start = fat16->hidden_sector + fat16->reserved_sectors;
		if (directory_to_open->cluster_begin_low == 0) // Root Dir ?
		{
			fseek
			(
				file_in,
				(sector_fatZone_start + fat16->number_of_FAT * fat16->FAT_size)
				* fat16->sector_size,
				SEEK_SET
			);
			directory_present = NULL;
		}
		else
		{
			uint32_t sector_dataZone_start = fat16->hidden_sector + fat16->reserved_sectors + fat16->number_of_FAT*fat16->FAT_size + 32;
			uint32_t sector_cluster_size = fat16->sectors_on_cluster;
			uint16_t cluster_content = directory_present->cluster_begin_low;
			byte_cluster_extant = sector_cluster_size * fat16->sector_size;
			fseek
			(
				file_in,
				fat16->sector_size * (
					sector_dataZone_start +
					sector_cluster_size*(cluster_content - 2)
					),
				SEEK_SET
			);
		}
		while (byte_cluster_extant > 0)
		{
			uint32_t bytes_read = fread(&directory_buffer, 1, sizeof(MainEntry), file_in);

			if (
				directory_buffer.file_name[0] == dir_name_to_open[0] &&
				directory_buffer.file_name[1] == dir_name_to_open[1] &&
				directory_buffer.file_name[2] == dir_name_to_open[2] &&
				directory_buffer.file_name[3] == dir_name_to_open[3] &&
				directory_buffer.file_name[4] == dir_name_to_open[4] &&
				directory_buffer.file_name[5] == dir_name_to_open[5] &&
				directory_buffer.file_name[6] == dir_name_to_open[6] &&
				directory_buffer.file_name[7] == dir_name_to_open[7]
				)
			{
				if (!directory_buffer.file_properties.Directory)
				{
#ifdef _DEBUG
					set_color(LIGHT_RED, BLACK);
					printf("\topen [%.8s] directory error\n", dir_name_to_open);
					set_color(WHITE, BLACK);
#endif
					return DIR_OPEN_ERROR;
				}
				else
				{
					*directory_to_open = directory_buffer;
#ifdef _DEBUG
					printf_entry_info_detail(1,"", &directory_buffer);
					set_color(LIGHT_RED, BLACK);
					printf("\topen [%.8s] directory successly\n", dir_name_to_open);
					set_color(WHITE, BLACK);
#endif
					return DIR_OPEN_SUCCESSLY;
				}
			}
			byte_cluster_extant -= bytes_read;
		}
		directory_to_open = NULL;
#ifdef _DEBUG
		set_color(LIGHT_RED, BLACK);
		printf("\t[%.8s] directory existing\n", dir_name_to_open);
		set_color(WHITE, BLACK);
#endif
		return DIR_NOT_EXISTING;
}

void print_ls_dir_contents
(
	LIST_DETAIL detail,
	char * char_before_info,
	FILE * file_in,
	BootSectorFAT * fat16,
	MainEntry * dir // = NULL if that is root dir
)
{
	MainEntry directory_buffer;
	uint32_t byte_cluster_extant = fat16->root_dir_entries * 32;
	uint32_t sector_fatZone_start = fat16->hidden_sector + fat16->reserved_sectors;
	if (dir->cluster_begin_low == 0) // Root Dir ?
	{
		fseek
		(
			file_in,
			(sector_fatZone_start + fat16->number_of_FAT * fat16->FAT_size)
			* fat16->sector_size,
			SEEK_SET
		);

	}
	else
	{
		uint32_t sector_dataZone_start = fat16->hidden_sector + fat16->reserved_sectors + fat16->number_of_FAT*fat16->FAT_size + 32;
		uint32_t sector_cluster_size = fat16->sectors_on_cluster;
		uint16_t cluster_content = dir->cluster_begin_low;
		byte_cluster_extant = sector_cluster_size * fat16->sector_size;
		fseek
		(
			file_in,
			fat16->sector_size * (
				sector_dataZone_start +
				sector_cluster_size*(cluster_content - 2)
				),
			SEEK_SET
		);
	}
	while (byte_cluster_extant > 0)
	{
		uint32_t bytes_read = fread(&directory_buffer, 1, sizeof(MainEntry), file_in);
#ifdef _DEBUG
		if (feof(file_in))
		{
			set_color(LIGHT_RED, BLACK);
			printf("\tend of file.\n");
			set_color(WHITE, BLACK);
			return;
		}
#endif
		if (
			directory_buffer.file_name[0] >= 32 && directory_buffer.file_name[0] <= 127 &&
			directory_buffer.file_name[1] >= 32 && directory_buffer.file_name[1] <= 127 &&
			directory_buffer.file_name[2] >= 32 && directory_buffer.file_name[2] <= 127 &&
			directory_buffer.file_name[3] >= 32 && directory_buffer.file_name[3] <= 127 &&
			directory_buffer.file_name[4] >= 32 && directory_buffer.file_name[4] <= 127 &&
			directory_buffer.file_name[5] >= 32 && directory_buffer.file_name[5] <= 127 &&
			directory_buffer.file_name[6] >= 32 && directory_buffer.file_name[6] <= 127 &&
			directory_buffer.file_name[7] >= 32 && directory_buffer.file_name[7] <= 127
			) if (detail)printf_entry_info_detail(TRUE,char_before_info, &directory_buffer);
			else printf_entry_name(TRUE,char_before_info, &directory_buffer);
			byte_cluster_extant -= bytes_read;
#ifdef _DEBUG
			set_color(LIGHT_RED, BLACK);
			printf("\tCluster extant %d, Bytes_to_read %d.\n", byte_cluster_extant, bytes_read);
			set_color(WHITE, BLACK);
#endif
	}
}

// return number of dir in entries
uint16_t put_ls_dir_contents
(
	FILE * file_in,
	FILE * file_out,
	BootSectorFAT * fat16,
	MainEntry * dir
)
{
	MainEntry directory_buffer;
	uint32_t byte_cluster_extant = fat16->root_dir_entries * 32;
	uint32_t sector_fatZone_start = fat16->hidden_sector + fat16->reserved_sectors;
	if (dir->cluster_begin_low == 0) // Root Dir ?
	{
		fseek
		(
			file_in,
			(sector_fatZone_start + fat16->number_of_FAT * fat16->FAT_size)
			* fat16->sector_size,
			SEEK_SET
		);

	}
	else
	{
		uint32_t sector_dataZone_start = fat16->hidden_sector + fat16->reserved_sectors + fat16->number_of_FAT*fat16->FAT_size + 32;
		uint32_t sector_cluster_size = fat16->sectors_on_cluster;
		uint16_t cluster_content = dir->cluster_begin_low;
		byte_cluster_extant = sector_cluster_size * fat16->sector_size;
		fseek
		(
			file_in,
			fat16->sector_size * (
				sector_dataZone_start +
				sector_cluster_size*(cluster_content - 2)
				),
			SEEK_SET
		);
	}
	uint16_t number_of_dir_in_entries = 0;
	while (byte_cluster_extant > 0)
	{
		uint32_t bytes_read = fread(&directory_buffer, 1, sizeof(MainEntry), file_in);
#ifdef _DEBUG
		set_color(LIGHT_RED, BLACK);
		if (feof(file_in))
		{
			printf("\tend of file.\n");
			return;
		}
		set_color(WHITE, BLACK);
#endif
		if (
			directory_buffer.file_name[0] >= 32 && directory_buffer.file_name[0] <= 127 &&
			directory_buffer.file_name[1] >= 32 && directory_buffer.file_name[1] <= 127 &&
			directory_buffer.file_name[2] >= 32 && directory_buffer.file_name[2] <= 127 &&
			directory_buffer.file_name[3] >= 32 && directory_buffer.file_name[3] <= 127 &&
			directory_buffer.file_name[4] >= 32 && directory_buffer.file_name[4] <= 127 &&
			directory_buffer.file_name[5] >= 32 && directory_buffer.file_name[5] <= 127 &&
			directory_buffer.file_name[6] >= 32 && directory_buffer.file_name[6] <= 127 &&
			directory_buffer.file_name[7] >= 32 && directory_buffer.file_name[7] <= 127
			)
		{
			fwrite(&directory_buffer, sizeof(MainEntry), 1, file_out);
			number_of_dir_in_entries++;
		}
		byte_cluster_extant -= bytes_read;
#ifdef _DEBUG
		set_color(LIGHT_RED, BLACK);
		printf("\tCluster extant %d, Bytes_to_read %d.\n", byte_cluster_extant, bytes_read);
		set_color(WHITE, BLACK);
#endif
	}
	return number_of_dir_in_entries;
}

/* Return root_entry */
MainEntry FAT16_init(FILE * file_in, BootSectorFAT *fat16)
{
	PartitionTable part_table[4];
	fseek(file_in, 0x1BE, SEEK_SET);
	fread(&part_table, sizeof(PartitionTable), 4, file_in);

	for (uint8_t i = 0; i < 4; i++)
		if (part_table[i].partition_type)
		{
			printf("Partition %d\n", i);
			printf_partition_info(&part_table[i]);

			fseek(file_in, 512 * part_table[i].LBA_addr, SEEK_SET);
			fread(fat16, sizeof(BootSectorFAT), 1, file_in);
			printf("Boot Sector %d\n", i);
			printf_fat_info(fat16);
		}
	fseek
	(
		file_in,
		(fat16->hidden_sector + fat16->reserved_sectors +
			fat16->number_of_FAT * fat16->FAT_size)	* fat16->sector_size,
		SEEK_SET
	);
	MainEntry Root_Entry;
	Root_Entry.cluster_begin_low = 0;
	//fread(&Root_Entry, sizeof(MainEntry), 1, file_in);
	return Root_Entry;
}