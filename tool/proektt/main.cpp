#include <jni.h>
#include <string>

// Вспомогательная функция для показа Toast
void showToast(JNIEnv* env, jobject context, const char* text) {
    // 1. Находим класс android.widget.Toast
    jclass toastClass = env->FindClass("android/widget/Toast");
    if (toastClass == nullptr) return;

    // 2. Получаем ID статического метода makeText(Context, CharSequence, int)
    jmethodID makeTextMethod = env->GetStaticMethodID(
        toastClass, 
        "makeText", 
        "(Landroid/content/Context;Ljava/lang/CharSequence;I)Landroid/widget/Toast;"
    );
    if (makeTextMethod == nullptr) return;

    // 3. Получаем ID метода show()
    jmethodID showMethod = env->GetMethodID(toastClass, "show", "()V");
    if (showMethod == nullptr) return;

    // 4. Создаем Java-строку из C-строки (поддерживает кириллицу в UTF-8)
    jstring jText = env->NewStringUTF(text);

    // 5. Вызываем Toast.makeText(context, "Тост", Toast.LENGTH_SHORT)
    // 0 = Toast.LENGTH_SHORT, 1 = Toast.LENGTH_LONG
    jobject toastObject = env->CallStaticObjectMethod(toastClass, makeTextMethod, context, jText, 0);

    // 6. Вызываем toast.show()
    if (toastObject != nullptr) {
        env->CallVoidMethod(toastObject, showMethod);
    }

    // 7. Очищаем локальные ссылки (важно для предотвращения утечек памяти)
    env->DeleteLocalRef(jText);
    env->DeleteLocalRef(toastObject);
    env->DeleteLocalRef(toastClass);
}

// Экспортируемая JNI-функция для вызова из Java/Kotlin
extern "C" JNIEXPORT void JNICALL
Java_com_example_myapp_MainActivity_callNativeToast(JNIEnv* env, jobject /* this */, jobject context) {
    showToast(env, context, "Тост");
}

