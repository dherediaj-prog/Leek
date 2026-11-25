#include "MacroDongleEntity.h"

MacroDongleEntity::MacroDongleEntity(const char* entityId)
    : id(entityId) {}

void MacroDongleEntity::init() {
    keyboard.init();
}

void MacroDongleEntity::dispose() {
    keyboard.dispose();
    queue.clear();
}
