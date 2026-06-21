//
// Created by raj on 6/21/26.
//

#ifndef CODECRAFTERS_SHELL_C_PARSER_H
#define CODECRAFTERS_SHELL_C_PARSER_H


/** Strips the newline
 *
 * @param input The string (the icommand)
 */
void trim_newline(char *input);

/** Slices the raw string into a command and a pointer to the arguments
 * @param input The string
 * @param command The first arg
 * @param args The args that follow it
 */
void parse_input(char *input, char **command, char **args);


void tokenize_input(char *input, char *exec_args[]);

#endif //CODECRAFTERS_SHELL_C_PARSER_H
