#include "update.h"

void update_init(UpdateService *service, int current_version)
{
    service->state = UPDATE_IDLE;
    service->current_version = current_version;
    service->remote_version = current_version;
    service->wifi_required = 1;
}

void update_notice_available(UpdateService *service, int remote_version)
{
    if (remote_version > service->current_version) {
        service->remote_version = remote_version;
        service->state = UPDATE_AVAILABLE;
    }
}

void update_request_exit(UpdateService *service)
{
    if (service->state == UPDATE_AVAILABLE) {
        service->state = UPDATE_EXIT_REQUESTED;
    }
}

int update_can_install(const UpdateService *service, int game_is_closed)
{
    return game_is_closed && service->wifi_required &&
           service->state == UPDATE_EXIT_REQUESTED;
}
