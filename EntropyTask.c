#include <stdio.h>
#include <stdbool.h>
#include <ctype.h>

#define FILE_NAME "/home/$USER/EntropyTask/Entropy.txt"

void scan_file(char *file_name, int *ratio, int *count, bool *history, bool *file_exists);

void task_give(char *file_name, int ratio, bool file_exists);
  int _generate_random(int max);
void show_history(bool *history, int count, bool file_exists);
void configure(char *file_name);

int main(void)
{
  int count, ratio, option;
  bool file_exists = false, history[256];

  scan_file(FILE_NAME, &ratio, &count, history, &file_exists);

  printf("--- Entropy Task v0.1 ---\n"
         "1) Give task             \n"
         "2) History               \n"
         "3) Configure             \n"
         "4) Leave                 \n"
         "-------------------------\n"
         "Enter option: "             );
  scanf("%d", &option);

  switch(option){
  case 1:
    task_give(FILE_NAME, ratio, file_exists);
    break;
  case 2:
    show_history(history, count, file_exists);
    break;
  case 3:
    configure(FILE_NAME);
    break;
  case 4:
    printf("Exiting program...\n");
    return 0;
  default:
    printf("Invalid option.\n");
    break;
  }
}

void scan_file(char *file_name, int *ratio, int *count, bool *history, bool *file_exists)
{
  FILE *ratio_file = fopen(file_name, "r");

  if (ratio_file == NULL) {
    printf("File not found! Configure first!\n");
    return;
  }
  *file_exists = true;

  int i = -1;
  char c;

  fscanf(ratio_file, "%d ", ratio);

  while ((c = getc(ratio_file)) != EOF) {
    i++;
    history[i] = c - '0';
  }
  *count = i;
  fclose(ratio_file);
}

void task_give(char *file_name, int ratio, bool file_exists)
{
  if (!file_exists) {
    printf("Must configure file first before giving a task!\n");
    return;
  }

  FILE *ratio_file = fopen(file_name, "a");
  int random = _generate_random(100);
  printf("-------------------------\n");
  if (random <= ratio) {
    printf("Work! (for 1hr)\n");
    putc('1', ratio_file);
  } else {
    printf("Chill! (for 1hr)\n");
    putc('0', ratio_file);
  }
  printf("-------------------------\n");
  fclose(ratio_file);
}

int _generate_random(int max)
{
  int big;
  FILE *urandom = fopen("/dev/urandom", "r");

  fread(&big, sizeof(int), 1, urandom);
  fclose(urandom);
  if (!max) return 0;
  return big > 0 ? (big % max) + 1 : -(big % max) + 1;
}

void show_history(bool *history, int count, bool file_exists)
{
  if (!file_exists) {
    printf("Must configure file first before listing history!\n");
    return;
  }

  int j = count > 10 ? count - 9 : 0;
  int p = 0;

  if (count == -1) {
    printf("No tasks found!\n");
    return;
  }

  printf("-------------------------\n"
         "Last 10 tasks:           \n");

  for (int i = count, m = 1; i >= j; i--, m++) {
    printf("%d. %s\n", m, history[i] ? "Work" : "Chill");
  }

  printf("-------------------------\n");

  printf("Work/Chill ratio:\n");
  for (int i = 0; i <= count; i++) {
    if (history[i])
      p++;
  }

  p = (100 * p) / (count + 1);

  printf("Work:                %d%%\n"
         "Chill:               %d%%\n"
         "-------------------------\n", p, 100 - p);

  return;
}

void configure(char *file_name)
{
  FILE *ratio_file;
  int ratio;
  char c;
  printf("Reset ratio and history (y/n)? ");
  scanf(" %c", &c);

  if (!(tolower(c) == 'y')) {
    printf("Exiting...\n");
    return;
  }

  ratio_file = fopen(file_name, "w");
  fclose(ratio_file);

  ratio_file = fopen(file_name, "a");
  printf("Enter new ratio of work (0-100%%): ");
  scanf("%d", &ratio);
  
  fprintf(ratio_file, "%d\n", ratio);
  fclose(ratio_file);
  printf("New ratio added.\n");
}
