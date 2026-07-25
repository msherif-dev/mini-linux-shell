#ifndef REDIRECTION_H
#define REDIRECTION_H

// يتحقق من وجود >, >>, < في argv وينفذ إعادة التوجيه المناسبة
void handle_redirection(char *argv[]);

#endif // REDIRECTION_H