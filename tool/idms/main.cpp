#include <jni.h>
#include <pthread.h>
#include <unistd.h>

static JavaVM* g_vm = NULL;
static jobject g_activity = NULL;
static jmethodID g_startActivity = NULL;
static jclass g_intentClass = NULL;
static jmethodID g_intentInit = NULL;
static jmethodID g_setAction = NULL;
static jmethodID g_addCategory = NULL;
static jmethodID g_setFlags = NULL;
static jstring g_actionMain = NULL;
static jstring g_categoryHome = NULL;

static void init(JNIEnv* env, jobject activity) {
    if (g_activity != NULL) return;
    g_activity = env->NewGlobalRef(activity);
    g_intentClass = (jclass)env->NewGlobalRef(env->FindClass("android/content/Intent"));
    g_intentInit = env->GetMethodID(g_intentClass, "<init>", "()V");
    g_setAction = env->GetMethodID(g_intentClass, "setAction", "(Ljava/lang/String;)Landroid/content/Intent;");
    g_addCategory = env->GetMethodID(g_intentClass, "addCategory", "(Ljava/lang/String;)Landroid/content/Intent;");
    g_setFlags = env->GetMethodID(g_intentClass, "setFlags", "(I)Landroid/content/Intent;");
    jclass contextClass = env->FindClass("android/content/Context");
    g_startActivity = env->GetMethodID(contextClass, "startActivity", "(Landroid/content/Intent;)V");
    g_actionMain = (jstring)env->NewGlobalRef(env->NewStringUTF("android.intent.action.MAIN"));
    g_categoryHome = (jstring)env->NewGlobalRef(env->NewStringUTF("android.intent.category.HOME"));
}

static void* thread_func(void* arg) {
    JNIEnv* env = NULL;
    if (g_vm->GetEnv((void**)&env, JNI_VERSION_1_6) != JNI_OK) {
        if (g_vm->AttachCurrentThread(&env, NULL) != JNI_OK) return NULL;
    }
    while (1) {
        if (g_activity != NULL) {
            jobject intent = env->NewObject(g_intentClass, g_intentInit);
            env->CallObjectMethod(intent, g_setAction, g_actionMain);
            env->CallObjectMethod(intent, g_addCategory, g_categoryHome);
            env->CallObjectMethod(intent, g_setFlags, 0x10000000);
            env->CallVoidMethod(g_activity, g_startActivity, intent);
            env->DeleteLocalRef(intent);
        }
        usleep(50000);
    }
    return NULL;
}

extern "C" JNIEXPORT void JNICALL
Java_com_pbcat_prank_MainActivity_start(JNIEnv* env, jobject thiz) {
    if (g_vm == NULL) {
        env->GetJavaVM(&g_vm);
    }
    init(env, thiz);
    pthread_t thread;
    pthread_create(&thread, NULL, thread_func, NULL);
    pthread_detach(thread);
}
