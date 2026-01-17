#pragma once

#include "quantum.h"
typedef enum {
    CHOSUNG_TYPE = 1,
    JUNGSUNG_TYPE,
    JONGSEONG_TYPE,

    DUBEOLSIK_JAUM,
    DUBEOLSIK_MOUM,
} SemoiType;

typedef struct {
    const uint8_t   from[3];
    const uint16_t  to[2];
    const SemoiType type;
} SemoiLayout;

// ----- One-hand (right hand) support ---------------------------------
// 세모이를 한손(오른손)으로 사용하기 위한 모드 구분 값
//   0 : 초성 입력 단계 (오른쪽 물리 글쇠 == 오른쪽 키매핑)
//   1 : 중·종성 입력 단계 (오른손 물리 글쇠 → 왼손 키매핑으로 변환)
typedef enum {
    ONEHAND_PHASE_CHOSUNG = 0,
    ONEHAND_PHASE_JUNGSUNG_JONGSEONG,
} SemoiOneHandPhase;

#ifdef SEMOI_ONEHAND_RIGHT_ENABLE
void              semoi_set_onehand_phase(SemoiOneHandPhase phase);
SemoiOneHandPhase semoi_get_onehand_phase(void);
#endif

void matrix_scan_semoi(void);
bool process_record_semoi(uint16_t keycode, keyrecord_t *record);
