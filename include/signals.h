#ifndef SIGNALS_H
#define SIGNALS_H

// يتجاهل الإشارة (يستخدم مع SIGINT في الـ shell الأب)
void ignore_signal(int sig);

// يجمع (reap) العمليات الخلفية المنتهية ويطبع رسالة
void reap_background_jobs(int sig);

#endif // SIGNALS_H
