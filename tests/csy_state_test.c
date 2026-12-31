#include "csy.h"
#include <assert.h>
#include <string.h>

int main(void)
{
    csy_app_t app;
    csy_init(&app);
    assert(app.screen == CSY_SCREEN_UPDATE_REQUIRED);
    assert(!csy_navigate(&app, CSY_SCREEN_COLLECTION));
    csy_set_connection(&app, true);
    csy_set_signed_in(&app, true);
    assert(app.screen == CSY_SCREEN_UPDATE_REQUIRED);
    csy_set_policy(&app, CSY_POLICY_CURRENT);
    assert(app.screen == CSY_SCREEN_HOME);
    assert(csy_navigate(&app, CSY_SCREEN_COLLECTION));
    assert(strcmp(csy_screen_name(app.screen), "Collection") == 0);
    assert(!csy_navigate(&app, CSY_SCREEN_OFFLINE));
    csy_set_policy(&app, CSY_POLICY_REQUIRED_UPDATE);
    assert(app.screen == CSY_SCREEN_UPDATE_REQUIRED);
    assert(!csy_navigate(&app, CSY_SCREEN_HOME));
    csy_set_policy(&app, CSY_POLICY_OPTIONAL_UPDATE);
    assert(app.screen == CSY_SCREEN_HOME);
    csy_set_connection(&app, false);
    assert(app.screen == CSY_SCREEN_OFFLINE);
    assert(!csy_navigate(&app, CSY_SCREEN_PACKS));
    csy_set_connection(&app, true);
    csy_set_signed_in(&app, false);
    assert(app.screen == CSY_SCREEN_SIGN_IN);
    csy_set_signed_in(&app, true);
    assert(app.screen == CSY_SCREEN_HOME);
    csy_set_policy(&app, (csy_policy_t)99);
    assert(app.screen == CSY_SCREEN_UPDATE_REQUIRED);
    assert(!csy_navigate(NULL, CSY_SCREEN_HOME));
    return 0;
}
