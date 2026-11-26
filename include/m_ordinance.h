#ifndef M_ORDINANCE_H
#define M_ORDINANCE_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define mOR_TIME_SHIFT_HOURS 3

extern int mOR_GetOrdinance(void);
extern const char* mOR_GetOrdinanceName(int ord);
extern void mOR_SetOrdinance(int ord);
extern void mOR_CommitOrdinance(const char* card_dir);
extern void mOR_ReloadOrdinance(void);
extern int mOR_GetTimeShift(void);
extern int mOR_IsBellBoom(void);
extern int mOR_IsBeautifulTown(void);
extern void mOR_OnOrdinanceChanged(void);

#ifdef __cplusplus
}
#endif

#endif /* M_ORDINANCE_H */
