#include "reach_finder.hpp"
#include "../../core/string_vault.hpp"
#include "../../core/memory_manager.hpp"

bool       ReachFinder::initialized      = false;
jclass     ReachFinder::game_mode_class   = nullptr;
jfieldID   ReachFinder::reach_field       = nullptr;
jmethodID  ReachFinder::get_reach_method  = nullptr;

static constexpr auto ENC_GAME_MODE_CLASS   = XOR_ENCRYPTED("net/minecraft/client/multiplayer/MultiPlayerGameMode");
static constexpr auto ENC_MC_GAME_MODE      = XOR_ENCRYPTED("gameMode");
static constexpr auto ENC_MC_GAME_MODE_SIG  = XOR_ENCRYPTED("Lnet/minecraft/client/multiplayer/MultiPlayerGameMode;");
static constexpr auto ENC_PICK_RANGE        = XOR_ENCRYPTED("destroyDelay");
static constexpr auto ENC_INT_TYPE          = XOR_ENCRYPTED("I");

static constexpr auto ENC_PLAYER_CLASS2     = XOR_ENCRYPTED("net/minecraft/world/entity/player/Player");
static constexpr auto ENC_GET_BLOCK_REACH   = XOR_ENCRYPTED("getBlockReach");
static constexpr auto ENC_DOUBLE_SIG2       = XOR_ENCRYPTED("()D");
static constexpr auto ENC_GET_ENTITY_REACH  = XOR_ENCRYPTED("getEntityReach");

static jfieldID  game_mode_field_id = nullptr;
static jmethodID entity_reach_method = nullptr;
static jclass    player_class_ref = nullptr;

bool ReachFinder::find_reach_value() {
    if (initialized) return true;
    if (!ClassResolver::ready) return false;

    auto jni = jni_env(JNIBridge::get_env());
    auto e = JNIBridge::get_env();
    char buf[256], sig[128];

    ENC_PLAYER_CLASS2.decrypt_into(buf);
    jclass player_local = jni->FindClass(e, buf);
    secure_zero(buf, sizeof(buf));
    if (!player_local) { jni->ExceptionClear(e); }

    if (player_local) {
        ENC_GET_ENTITY_REACH.decrypt_into(buf);
        ENC_DOUBLE_SIG2.decrypt_into(sig);
        entity_reach_method = jni->GetMethodID(e, player_local, buf, sig);
        secure_zero(buf, sizeof(buf)); secure_zero(sig, sizeof(sig));

        if (!entity_reach_method) {
            jni->ExceptionClear(e);
            ENC_GET_BLOCK_REACH.decrypt_into(buf);
            ENC_DOUBLE_SIG2.decrypt_into(sig);
            entity_reach_method = jni->GetMethodID(e, player_local, buf, sig);
            secure_zero(buf, sizeof(buf)); secure_zero(sig, sizeof(sig));
            if (!entity_reach_method) jni->ExceptionClear(e);
        }

        if (entity_reach_method) {
            player_class_ref = static_cast<jclass>(jni->NewGlobalRef(e, player_local));
        }
        jni->DeleteLocalRef(e, player_local);
    }

    ENC_GAME_MODE_CLASS.decrypt_into(buf);
    jclass gm_local = jni->FindClass(e, buf);
    secure_zero(buf, sizeof(buf));

    if (gm_local) {
        game_mode_class = static_cast<jclass>(jni->NewGlobalRef(e, gm_local));
        jni->DeleteLocalRef(e, gm_local);

        ENC_MC_GAME_MODE.decrypt_into(buf);
        ENC_MC_GAME_MODE_SIG.decrypt_into(sig);
        game_mode_field_id = jni->GetFieldID(e, ClassResolver::classes.minecraft_class, buf, sig);
        secure_zero(buf, sizeof(buf)); secure_zero(sig, sizeof(sig));
        if (!game_mode_field_id) jni->ExceptionClear(e);
    } else {
        jni->ExceptionClear(e);
    }

    initialized = true;
    return entity_reach_method != nullptr || game_mode_class != nullptr;
}

float ReachFinder::get_current_reach() {
    auto jni = jni_env(JNIBridge::get_env());
    auto e = JNIBridge::get_env();

    jobject mc = FieldAccessor::get_minecraft_instance();
    if (!mc) return 3.0f;

    if (entity_reach_method) {
        jobject player = FieldAccessor::get_player(mc);
        if (player) {
            double reach = jni->CallDoubleMethod(e, player, entity_reach_method);
            jni->DeleteLocalRef(e, player);
            jni->DeleteLocalRef(e, mc);
            return static_cast<float>(reach);
        }
    }

    jni->DeleteLocalRef(e, mc);
    return 3.0f;
}

void ReachFinder::set_reach(float value) {
    (void)value;
}

void ReachFinder::cleanup() {
    auto jni = jni_env(JNIBridge::get_env());
    auto e = JNIBridge::get_env();
    if (e) {
        if (game_mode_class)   jni->DeleteGlobalRef(e, game_mode_class);
        if (player_class_ref)  jni->DeleteGlobalRef(e, player_class_ref);
    }
    game_mode_class = nullptr;
    player_class_ref = nullptr;
    entity_reach_method = nullptr;
    game_mode_field_id = nullptr;
    initialized = false;
}
