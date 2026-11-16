#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include <stdint.h>

/* ---- Trạng thái hệ thống (status < 10: AUTO, 10..19: MANUAL, 20..: TUNING) ---- */
#define INIT              0
#define AUTO_RED1_GREEN2  1
#define AUTO_RED1_AMBER2  2
#define AUTO_GREEN1_RED2  3
#define AUTO_AMBER1_RED2  4
#define AUTO_ALL_RED      5   /* chờ 1 s cả 2 tuyến đỏ sau khi vào chế độ AUTO */

#define MAN_INIT          10  /* cả 2 tuyến đỏ, chờ người dùng bấm nút */
#define MAN_RED1_GREEN2   11
#define MAN_GREEN1_RED2   12
#define MAN_RED1_AMBER2   13  /* vàng chuyển tiếp, tự kết thúc sau time_amber */
#define MAN_AMBER1_RED2   14
#define MAN_ALL_RED       15  /* đỏ-đỏ, chờ nút 1 (MAN_INIT chỉ chạy 1 lần để khởi tạo) */

#define TUNING_INIT       20
#define TUNING_RED        21
#define TUNING_AMBER      22
#define TUNING_GREEN      23

extern int status;

/* Thời gian cài đặt (đơn vị: giây). Ràng buộc: time_red == time_green + time_amber */
extern int time_red;
extern int time_amber;
extern int time_green;

/* Dữ liệu môi trường từ DHT20 */
extern float env_temp;
extern float env_humi;
extern int   env_valid;   /* 1: lần đọc gần nhất thành công */

#endif /* INC_GLOBAL_H_ */
