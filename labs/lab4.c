#define _POSIX_C_SOURCE 200809L

#define BUF_SIZE 256

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void *sbrk(intptr_t increment);

struct header {
  uint64_t size;
  struct header *next;
};

void handle_error(const char *msg) {
  perror(msg);
  exit(EXIT_FAILURE);
}

void print_out(char *format, void *data, size_t data_size) {
  char buf[BUF_SIZE];
  ssize_t len =
      snprintf(buf, BUF_SIZE, format,
               data_size == sizeof(uint64_t) ? *(uint64_t *)data : (uint64_t) * (void **)data);
  if (len < 0) {
    handle_error("snprintf");
  }
  write(STDOUT_FILENO, buf, len);
}

void print_headers(struct header *block1, struct header *block2) {
  print_out("first block:       %p\n", &block1, sizeof(block1));
  print_out("second block:      %p\n", &block2, sizeof(block2));

  print_out("first block size:  %lu\n", &(block1->size), sizeof(block1->size));
  print_out("first block next:  %p\n", &(block1->next), sizeof(block1->next));

  print_out("second block size: %lu\n", &(block2->size), sizeof(block2->size));
  print_out("second block next: %p\n", &(block2->next), sizeof(block2->next));
}

int main(void) {
  void *heap_start = sbrk(256);
  if (heap_start == (void *)-1) {
    handle_error("sbrk failed");
  }

  struct header *block1 = (struct header *)heap_start;

  struct header *block2 = (struct header *)((char *)heap_start + 128);

  block1->size = 128;
  block1->next = NULL;

  block2->size = 128;
  block2->next = block1;

  size_t header_size = sizeof(struct header);
  size_t data_size_to_fill = 128 - header_size;

  void *data1_start = (void *)(block1 + 1);
  void *data2_start = (void *)(block2 + 1);

  // print_headers(block1, block2);

  memset(data1_start, 0, data_size_to_fill);
  memset(data2_start, 1, data_size_to_fill);

  print_headers(block1, block2);

  unsigned char *d1 = (unsigned char *)data1_start;
  for (size_t i = 0; i < data_size_to_fill; i++) {
    uint64_t val = (uint64_t)d1[i];
    print_out("%lu\n", &val, sizeof(val));
  }

  unsigned char *d2 = (unsigned char *)data2_start;
  for (size_t i = 0; i < data_size_to_fill; i++) {
    uint64_t val = (uint64_t)d2[i];
    print_out("%lu\n", &val, sizeof(val));
  }

  return 0;
}
