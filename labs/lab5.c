#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

struct header {
  uint64_t size;
  struct header *next;
  int id;
};

void initialize_block(struct header *block, uint64_t size, struct header *next, int id) {
  block->size = size;
  block->next = next;
  block->id = id;
}

int find_first_fit(struct header *free_list_ptr, uint64_t size) {

  struct header *current = free_list_ptr;

  while (current != NULL) {
    if (current->size >= size) {
      return current->id;
    }
    current = current->next;
  }
  return -1;
}

int find_best_fit(struct header *free_list_ptr, uint64_t size) {

  struct header *current = free_list_ptr;
  int best_fit_id = -1;
  uint64_t min_difference = (uint64_t)-1;

  while (current != NULL) {
    if (current->size >= size) {
      uint64_t difference = current->size - size;
      if (best_fit_id == -1 || difference < min_difference) {
        min_difference = difference;
        best_fit_id = current->id;
      }
    }
    current = current->next;
  }
  return best_fit_id;
}

int find_worst_fit(struct header *free_list_ptr, uint64_t size) {

  struct header *current = free_list_ptr;
  int worst_fit_id = -1;
  uint64_t max_size = 0;

  while (current != NULL) {
    if (current->size >= size) {
      if (worst_fit_id == -1 || current->size > max_size) {
        max_size = current->size;
        worst_fit_id = current->id;
      }
    }
    current = current->next;
  }
  return worst_fit_id;
}

int main(void) {

  struct header *free_block1 = (struct header *)malloc(sizeof(struct header));
  struct header *free_block2 = (struct header *)malloc(sizeof(struct header));
  struct header *free_block3 = (struct header *)malloc(sizeof(struct header));
  struct header *free_block4 = (struct header *)malloc(sizeof(struct header));
  struct header *free_block5 = (struct header *)malloc(sizeof(struct header));

  initialize_block(free_block1, 6, free_block2, 1);
  initialize_block(free_block2, 12, free_block3, 2);
  initialize_block(free_block3, 24, free_block4, 3);
  initialize_block(free_block4, 8, free_block5, 4);
  initialize_block(free_block5, 4, NULL, 5);

  struct header *free_list_ptr = free_block1;

  int first_fit_id = find_first_fit(free_list_ptr, 7);
  int best_fit_id = find_best_fit(free_list_ptr, 7);
  int worst_fit_id = find_worst_fit(free_list_ptr, 7);

  printf("The ID for First-Fit algorithm is: %d\n", first_fit_id);
  printf("The ID for Best-Fit algorithm is: %d\n", best_fit_id);
  printf("The ID for Worst-Fit algorithm is: %d\n", worst_fit_id);

  free(free_block1);
  free(free_block2);
  free(free_block3);
  free(free_block4);
  free(free_block5);

  return 0;
}

/*
 * Part 2: Coalescing Contiguous Free Blocks
 *
 * We want to find the right place to put a newly freed block in the sorted free_list.
 * We need the free block before (previous_block) and the one after (next_block).
 *
 * next block:
 *
 * --> (address + size) to see if contiguous
 * if newly_freed_block.address + newly_freed_block.size == next_block.address
 * --> contiguous so coalesce
 *   newly_freed_block.size = newly_freed_block.size + next_block.size
 *   newly_freed_block.next = next_block.next
 * else:
 *   newly_freed_block.next = next_block
 *
 *
 * previous block:
 *
 * if previous_block != NULL AND previous_block.address + previous_block.size ==
 * newly_freed_block.address
 * --> contiguous, coalesce newly_freed_block into previous_block
 *    previous_block.size = previous_block.size + newly_freed_block.size
 *    previous_block.next = newly_freed_block.next
 * else if previous_block != NULL:
 *    --> not contiguous so link
 *    previous_block.next = newly_freed_block
 * else:
 *    --> no previous block, so new block is at the start
 *    free_list_head = newly_freed_block
 *
 */
