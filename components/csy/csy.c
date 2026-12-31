#include "csy.h"

static void reconcile(csy_app_t *app)
{
    if (app->policy == CSY_POLICY_UNKNOWN ||
        app->policy == CSY_POLICY_REQUIRED_UPDATE) {
        app->screen = CSY_SCREEN_UPDATE_REQUIRED;
    } else if (!app->online) {
        app->screen = CSY_SCREEN_OFFLINE;
    } else if (!app->signed_in) {
        app->screen = CSY_SCREEN_SIGN_IN;
    } else if (app->screen != CSY_SCREEN_HOME &&
               app->screen != CSY_SCREEN_COLLECTION &&
               app->screen != CSY_SCREEN_PACKS &&
               app->screen != CSY_SCREEN_PROFILE) {
        app->screen = CSY_SCREEN_HOME;
    }
}

void csy_init(csy_app_t *app)
{
    if (!app) return;
    *app = (csy_app_t){ .screen = CSY_SCREEN_UPDATE_REQUIRED,
                        .policy = CSY_POLICY_UNKNOWN };
}

void csy_set_connection(csy_app_t *app, bool online)
{
    if (!app) return;
    app->online = online;
    reconcile(app);
}

void csy_set_signed_in(csy_app_t *app, bool signed_in)
{
    if (!app) return;
    app->signed_in = signed_in;
    reconcile(app);
}

void csy_set_policy(csy_app_t *app, csy_policy_t policy)
{
    if (!app) return;
    if (policy < CSY_POLICY_UNKNOWN || policy > CSY_POLICY_REQUIRED_UPDATE)
        policy = CSY_POLICY_UNKNOWN;
    app->policy = policy;
    reconcile(app);
}

bool csy_navigate(csy_app_t *app, csy_screen_t screen)
{
    if (!app || !app->online || !app->signed_in ||
        (app->policy != CSY_POLICY_CURRENT &&
         app->policy != CSY_POLICY_OPTIONAL_UPDATE)) return false;
    if (screen != CSY_SCREEN_HOME && screen != CSY_SCREEN_COLLECTION &&
        screen != CSY_SCREEN_PACKS && screen != CSY_SCREEN_PROFILE) return false;
    app->screen = screen;
    return true;
}

const char *csy_screen_name(csy_screen_t screen)
{
    switch (screen) {
    case CSY_SCREEN_UPDATE_REQUIRED: return "Update required";
    case CSY_SCREEN_OFFLINE: return "Offline";
    case CSY_SCREEN_SIGN_IN: return "Sign in";
    case CSY_SCREEN_HOME: return "CSY Home";
    case CSY_SCREEN_COLLECTION: return "Collection";
    case CSY_SCREEN_PACKS: return "Packs";
    case CSY_SCREEN_PROFILE: return "Profile";
    default: return "Unknown";
    }
}
