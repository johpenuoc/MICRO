#ifndef RERR_H
#define RERR_H


void raise_err(char *code);
void raise_uterr();
int line_of(int *token_num, LineMapping *line_info);
void cinto_surr(char *copy_from, char *copy_into, char surr_with);
void raise(char **errs, int argln);

#endif
