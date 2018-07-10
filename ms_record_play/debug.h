/* auxiliary debug constructions */

#ifndef __DEBUG_H__
#define __DEBUG_H__
#define __FILENAME__ (strrchr(__FILE__, '/') ? strrchr(__FILE__, '/') + 1 : __FILE__)

#ifdef DEBUG_MSR
#define dbg(format, ...) \
do { \
	printf("%s#%d:" format "\n", __FILENAME__,__LINE__, __VA_ARGS__); \
} while (0)
#else
#define dbg(format, arg...)
#endif

#endif /* __DEBUG_H__ */
