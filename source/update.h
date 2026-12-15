#ifndef DRIVE_UPDATE_H
#define DRIVE_UPDATE_H

typedef enum UpdateState {
    UPDATE_IDLE = 0,
    UPDATE_AVAILABLE,
    UPDATE_EXIT_REQUESTED,
    UPDATE_READY_FOR_INSTALL
} UpdateState;

typedef struct UpdateService {
    UpdateState state;
    int current_version;
    int remote_version;
    int wifi_required;
} UpdateService;

void update_init(UpdateService *service, int current_version);
void update_notice_available(UpdateService *service, int remote_version);
void update_request_exit(UpdateService *service);
int update_can_install(const UpdateService *service, int game_is_closed);

#endif
