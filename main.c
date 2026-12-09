#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char* buffer;
  size_t buffer_length;
  size_t input_length;
} input_buffer;

 input_buffer* init_input_buffer() {
  input_buffer* ib = (input_buffer*)malloc(sizeof(input_buffer));
  ib->buffer = malloc(100 + 1);
  if(ib->buffer == NULL) {
    printf("Unsuccesful buffer init\n");
    exit(EXIT_FAILURE);
  }
  ib->buffer_length = 0;
  ib->input_length = 0;

  return ib;
}

void print_prompt() {
  printf("db > ");
}

void read_input(input_buffer* ib) {
  ssize_t bytes_read = getline(&(ib->buffer), &(ib->buffer_length), stdin);

  if(bytes_read <= 0) {
    printf("Buffer could not be allocated\n");
    exit(EXIT_SUCCESS);
  }

  // remove delimeter from input_length and buffer chars
  ib->input_length = bytes_read - 1;
  ib->buffer[bytes_read - 1] = 0;
}

void close_input_buffer(input_buffer* ib) {
  free(ib->buffer);
  free(ib);
}

void free_input_buffer(input_buffer* ib) {
  free(ib->buffer);
  free(ib);
}

int main(void) {
  input_buffer* ib = init_input_buffer();

  while(1) {
    print_prompt();
    read_input(ib);

    if(strcmp(ib->buffer, ".exit") == 0) {
      close_input_buffer(ib);
      exit(EXIT_SUCCESS);
    } else {
      printf("Unknown command '%s'\n", ib->buffer);
    }
  }
  return 0;
}

