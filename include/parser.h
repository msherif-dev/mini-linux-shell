#ifndef PARSER_H
#define PARSER_H

void parse_command(char *command , char *argv[]);

int split_by_pipe(char *command, char *commands[]);


#endif 