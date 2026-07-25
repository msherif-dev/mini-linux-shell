#ifndef BUILTIN_H
#define BUILTIN_H

// ينفذ الأوامر الداخلية (exit, cd, pwd)
// يرجع: 0 = ليس built-in, 1 = تم التنفيذ, 2 = طلب exit
int execute_builtin(char *argv[]);

#endif // BUILTIN_H
