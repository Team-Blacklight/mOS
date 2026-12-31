#ifndef MOS_CSY_H
#define MOS_CSY_H

#include <stdbool.h>
#include <stdint.h>

/* Hardware-independent CSY app state. Rendering and networking are supplied
 * by mOS; no account secrets or network credentials belong in this state. */
typedef enum {
    CSY_SCREEN_UPDATE_REQUIRED,
    CSY_SCREEN_OFFLINE,
    CSY_SCREEN_SIGN_IN,
    CSY_SCREEN_HOME,
    CSY_SCREEN_COLLECTION,
    CSY_SCREEN_PACKS,
    CSY_SCREEN_PROFILE
} csy_screen_t;

typedef enum {
    CSY_POLICY_UNKNOWN,
    CSY_POLICY_CURRENT,
    CSY_POLICY_OPTIONAL_UPDATE,
    CSY_POLICY_REQUIRED_UPDATE
} csy_policy_t;

typedef struct {
    csy_screen_t screen;
    csy_policy_t policy;
    bool online;
    bool signed_in;
} csy_app_t;

/* Initialize on each launch. Policy must be verified before entering the app. */
void csy_init(csy_app_t *app);
void csy_set_connection(csy_app_t *app, bool online);
void csy_set_signed_in(csy_app_t *app, bool signed_in);
/* Call only with a policy result from the mOS/CSY policy integration. */
void csy_set_policy(csy_app_t *app, csy_policy_t policy);
/* Navigate to a supported screen; returns false if access is blocked. */
bool csy_navigate(csy_app_t *app, csy_screen_t screen);
const char *csy_screen_name(csy_screen_t screen);
#define CSY_CLIENT_VERSION "0.1.0-dev"
#endif
