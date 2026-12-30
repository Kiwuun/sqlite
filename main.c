#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <sys/types.h>

typedef struct {
  char* buffer;
  size_t buffer_length;
  size_t input_length;
} input_buffer;

typedef enum {
  META_COMMAND_SUCCESS,
  META_COMMAND_UNRECOGNIZED_COMMAND
} meta_command_result;

typedef enum {
  PREPARE_SUCCESS,
  PREPARE_UNRECOGNIZED_STATEMENT,
  PREPARSE_SYNTAX_ERROR
} prepare_result;

typedef enum {
  STATEMENT_INSERT,
  STATEMENT_SELECT
} statement_type;

// ROW AND COLUMN INFORMATION
#define COLUMN_USERNAME_SIZE 32
#define COLUMN_EMAIL_SIZE 255
#define size_of_attribute(Struct, Attribute) sizeof(((Struct*)0)->Attribute)

typedef struct {
  uint32_t id;
  char username[COLUMN_USERNAME_SIZE];
  char email[COLUMN_EMAIL_SIZE];
} Row;

// More general row information
const uint32_t ID_SIZE = size_of_attribute(Row, id);
const uint32_t USERNAME_SIZE = size_of_attribute(Row, username);
const uint32_t EMAIL_SIZE = size_of_attribute(Row, email);
const uint32_t ID_OFFSET = 0;
const uint32_t USERNAME_OFFSET = ID_OFFSET + ID_SIZE;
const uint32_t EMAIL_OFFSET = USERNAME_OFFSET + USERNAME_SIZE;
const uint32_t ROW_SIZE = ID_SIZE + USERNAME_SIZE + EMAIL_SIZE;

typedef struct {
  statement_type type;
  Row row_to_insert;
} Statement;

void serialize_row(Row* source, void* destination) {
  memcpy(destination + ID_OFFSET, &(source->id), ID_SIZE);
  memcpy(destination + USERNAME_OFFSET, &(source->username), USERNAME_SIZE);
  memcpy(destination + EMAIL_OFFSET, &(source->email), EMAIL_SIZE);
}

void deserialize_row(void* source, Row* destination) {
  memcpy(&(destination->id), source + ID_OFFSET, ID_SIZE);
  memcpy(&(destination->username), source + USERNAME_OFFSET, USERNAME_SIZE);
  memcpy(&(destination->email), source + EMAIL_OFFSET, EMAIL_SIZE);
}

// Table information
const uint32_t PAGE_SIZE = 4096;
#define TABLE_MAX_PAGES 100
const uint32_t ROWS_PER_PAGE = PAGE_SIZE / ROW_SIZE;
const uint32_t MAX_TABLE_ROWS = ROWS_PER_PAGE * TABLE_MAX_PAGES;

typedef struct {
  uint32_t num_rows;
  void* pages[TABLE_MAX_PAGES];
} Table;

void* row_slot(Table* table, uint32_t row_num) {
  uint32_t page_number = row_num / ROWS_PER_PAGE;
  void* page = table->pages[page_number];
  if(page == NULL) {
    page = table->pages[page_number] = malloc(PAGE_SIZE);
  }
  uint32_t row_offset = row_num % ROWS_PER_PAGE;
  uint32_t byte_offset = row_offset * ROW_SIZE;
  return page + byte_offset;
}

 input_buffer* init_input_buffer() {
  input_buffer* ib = (input_buffer*)malloc(sizeof(input_buffer));
  if(ib == NULL) {
    printf("Unsuccesful buffer init\n");
    exit(EXIT_FAILURE);
  }
  ib->buffer = NULL;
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

meta_command_result do_meta_command(input_buffer* ib) {
  if(strcmp(ib->buffer, ".exit") == 0) {
    exit(EXIT_SUCCESS);
  } else {
    return META_COMMAND_UNRECOGNIZED_COMMAND;
  }
}

prepare_result prepare_statement(input_buffer* ib, Statement* statement) {
  if(strncmp(ib->buffer, "insert", 6) == 0) {
    statement->type = STATEMENT_INSERT;
    // Parse insert statement params "insert 1 kiwi gmail@gmail.com" into the statement
    int args_assigned = sscanf(ib->buffer, "insert %d %s %s", &(statement->row_to_insert.id),
        statement->row_to_insert.username, statement->row_to_insert.email);
    if(args_assigned < 3) {
      return PREPARSE_SYNTAX_ERROR;
    }
    return PREPARE_SUCCESS;
  }
  if (strcmp(ib->buffer, "select") == 0) {
    statement->type = STATEMENT_SELECT;
    return PREPARE_SUCCESS;
  }

  return PREPARE_UNRECOGNIZED_STATEMENT;
}

void execute_statement(Statement* statement) {
  switch (statement->type) {
    case (STATEMENT_INSERT):
      printf("This is where we would do an insert.\n");
      break;
    case (STATEMENT_SELECT):
      printf("This is where we would do a select.\n");
      break;
  }
}

int main(void) {
  input_buffer* ib = init_input_buffer();

  while(1) {
    print_prompt();
    read_input(ib);

    if(ib->buffer[0] == '.') {
      switch(do_meta_command(ib)) {
        case (META_COMMAND_SUCCESS):
          continue;
        case (META_COMMAND_UNRECOGNIZED_COMMAND):
          printf("Unrecognized commans '%s'\n", ib->buffer);
          continue;
      }
    }

      Statement statement;
      switch(prepare_statement(ib, &statement)) {
        case (PREPARE_SUCCESS):
          break;
        case (PREPARE_UNRECOGNIZED_STATEMENT):
          printf("Unrecognized keyword at start of '%s'\n", ib->buffer);
          continue;
      }

      execute_statement(&statement);
      printf("Executed\n");
    }
  return 0;
}
