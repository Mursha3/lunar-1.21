#pragma once
#include "pic_runtime.hpp"

typedef void*           jobject;
typedef jobject         jclass;
typedef jobject         jstring;
typedef jobject         jarray;
typedef jobject         jobjectArray;
typedef jobject         jthrowable;
typedef jobject         jweak;
typedef int32_t         jint;
typedef int64_t         jlong;
typedef uint8_t         jboolean;
typedef int8_t          jbyte;
typedef uint16_t        jchar;
typedef int16_t         jshort;
typedef float           jfloat;
typedef double          jdouble;
typedef jint            jsize;
typedef void*           jmethodID;
typedef void*           jfieldID;

#define JNI_VERSION_1_8 0x00010008
#define JNI_OK          0
#define JNI_FALSE       0
#define JNI_TRUE        1

struct JavaVMAttachArgs {
    jint    version;
    char*   name;
    jobject group;
};

typedef void* JavaVM;
typedef void* JNIEnv;

struct JNINativeInterface_ {
    void* reserved0;
    void* reserved1;
    void* reserved2;
    void* reserved3;

    jint    (*GetVersion)(JNIEnv*);                                                          // 4
    jclass  (*DefineClass)(JNIEnv*, const char*, jobject, const jbyte*, jsize);               // 5
    jclass  (*FindClass)(JNIEnv*, const char*);                                              // 6
    jmethodID (*FromReflectedMethod)(JNIEnv*, jobject);                                      // 7
    jfieldID  (*FromReflectedField)(JNIEnv*, jobject);                                       // 8
    jobject (*ToReflectedMethod)(JNIEnv*, jclass, jmethodID, jboolean);                      // 9
    jclass  (*GetSuperclass)(JNIEnv*, jclass);                                               // 10
    jboolean (*IsAssignableFrom)(JNIEnv*, jclass, jclass);                                   // 11
    jobject (*ToReflectedField)(JNIEnv*, jclass, jfieldID, jboolean);                        // 12
    jint    (*Throw)(JNIEnv*, jthrowable);                                                   // 13
    jint    (*ThrowNew)(JNIEnv*, jclass, const char*);                                       // 14
    jthrowable (*ExceptionOccurred)(JNIEnv*);                                                // 15
    void    (*ExceptionDescribe)(JNIEnv*);                                                   // 16
    void    (*ExceptionClear)(JNIEnv*);                                                      // 17
    void    (*FatalError)(JNIEnv*, const char*);                                             // 18
    jint    (*PushLocalFrame)(JNIEnv*, jint);                                                // 19
    jobject (*PopLocalFrame)(JNIEnv*, jobject);                                              // 20
    jobject (*NewGlobalRef)(JNIEnv*, jobject);                                               // 21
    void    (*DeleteGlobalRef)(JNIEnv*, jobject);                                            // 22
    void    (*DeleteLocalRef)(JNIEnv*, jobject);                                             // 23
    jboolean (*IsSameObject)(JNIEnv*, jobject, jobject);                                     // 24
    jobject (*NewLocalRef)(JNIEnv*, jobject);                                                // 25
    jint    (*EnsureLocalCapacity)(JNIEnv*, jint);                                           // 26
    jobject (*AllocObject)(JNIEnv*, jclass);                                                 // 27
    jobject (*NewObject)(JNIEnv*, jclass, jmethodID, ...);                                   // 28
    jobject (*NewObjectV)(JNIEnv*, jclass, jmethodID, void*);                                // 29
    jobject (*NewObjectA)(JNIEnv*, jclass, jmethodID, void*);                                // 30
    jclass  (*GetObjectClass)(JNIEnv*, jobject);                                             // 31
    jboolean (*IsInstanceOf)(JNIEnv*, jobject, jclass);                                      // 32
    jmethodID (*GetMethodID)(JNIEnv*, jclass, const char*, const char*);                     // 33
    jobject (*CallObjectMethod)(JNIEnv*, jobject, jmethodID, ...);                           // 34
    jobject (*CallObjectMethodV)(JNIEnv*, jobject, jmethodID, void*);                        // 35
    jobject (*CallObjectMethodA)(JNIEnv*, jobject, jmethodID, void*);                        // 36
    jboolean (*CallBooleanMethod)(JNIEnv*, jobject, jmethodID, ...);                         // 37
    jboolean (*CallBooleanMethodV)(JNIEnv*, jobject, jmethodID, void*);                      // 38
    jboolean (*CallBooleanMethodA)(JNIEnv*, jobject, jmethodID, void*);                      // 39
    jbyte   (*CallByteMethod)(JNIEnv*, jobject, jmethodID, ...);                             // 40
    jbyte   (*CallByteMethodV)(JNIEnv*, jobject, jmethodID, void*);                          // 41
    jbyte   (*CallByteMethodA)(JNIEnv*, jobject, jmethodID, void*);                          // 42
    jchar   (*CallCharMethod)(JNIEnv*, jobject, jmethodID, ...);                             // 43
    jchar   (*CallCharMethodV)(JNIEnv*, jobject, jmethodID, void*);                          // 44
    jchar   (*CallCharMethodA)(JNIEnv*, jobject, jmethodID, void*);                          // 45
    jshort  (*CallShortMethod)(JNIEnv*, jobject, jmethodID, ...);                            // 46
    jshort  (*CallShortMethodV)(JNIEnv*, jobject, jmethodID, void*);                         // 47
    jshort  (*CallShortMethodA)(JNIEnv*, jobject, jmethodID, void*);                         // 48
    jint    (*CallIntMethod)(JNIEnv*, jobject, jmethodID, ...);                              // 49
    jint    (*CallIntMethodV)(JNIEnv*, jobject, jmethodID, void*);                           // 50
    jint    (*CallIntMethodA)(JNIEnv*, jobject, jmethodID, void*);                           // 51
    jlong   (*CallLongMethod)(JNIEnv*, jobject, jmethodID, ...);                             // 52
    jlong   (*CallLongMethodV)(JNIEnv*, jobject, jmethodID, void*);                          // 53
    jlong   (*CallLongMethodA)(JNIEnv*, jobject, jmethodID, void*);                          // 54
    jfloat  (*CallFloatMethod)(JNIEnv*, jobject, jmethodID, ...);                            // 55
    jfloat  (*CallFloatMethodV)(JNIEnv*, jobject, jmethodID, void*);                         // 56
    jfloat  (*CallFloatMethodA)(JNIEnv*, jobject, jmethodID, void*);                         // 57
    jdouble (*CallDoubleMethod)(JNIEnv*, jobject, jmethodID, ...);                           // 58
    jdouble (*CallDoubleMethodV)(JNIEnv*, jobject, jmethodID, void*);                        // 59
    jdouble (*CallDoubleMethodA)(JNIEnv*, jobject, jmethodID, void*);                        // 60
    void    (*CallVoidMethod)(JNIEnv*, jobject, jmethodID, ...);                             // 61
    void    (*CallVoidMethodV)(JNIEnv*, jobject, jmethodID, void*);                          // 62
    void    (*CallVoidMethodA)(JNIEnv*, jobject, jmethodID, void*);                          // 63
    jobject (*CallNonvirtualObjectMethod)(JNIEnv*, jobject, jclass, jmethodID, ...);         // 64
    jobject (*CallNonvirtualObjectMethodV)(JNIEnv*, jobject, jclass, jmethodID, void*);      // 65
    jobject (*CallNonvirtualObjectMethodA)(JNIEnv*, jobject, jclass, jmethodID, void*);      // 66
    jboolean (*CallNonvirtualBooleanMethod)(JNIEnv*, jobject, jclass, jmethodID, ...);       // 67
    jboolean (*CallNonvirtualBooleanMethodV)(JNIEnv*, jobject, jclass, jmethodID, void*);    // 68
    jboolean (*CallNonvirtualBooleanMethodA)(JNIEnv*, jobject, jclass, jmethodID, void*);    // 69
    jbyte   (*CallNonvirtualByteMethod)(JNIEnv*, jobject, jclass, jmethodID, ...);           // 70
    jbyte   (*CallNonvirtualByteMethodV)(JNIEnv*, jobject, jclass, jmethodID, void*);        // 71
    jbyte   (*CallNonvirtualByteMethodA)(JNIEnv*, jobject, jclass, jmethodID, void*);        // 72
    jchar   (*CallNonvirtualCharMethod)(JNIEnv*, jobject, jclass, jmethodID, ...);           // 73
    jchar   (*CallNonvirtualCharMethodV)(JNIEnv*, jobject, jclass, jmethodID, void*);        // 74
    jchar   (*CallNonvirtualCharMethodA)(JNIEnv*, jobject, jclass, jmethodID, void*);        // 75
    jshort  (*CallNonvirtualShortMethod)(JNIEnv*, jobject, jclass, jmethodID, ...);          // 76
    jshort  (*CallNonvirtualShortMethodV)(JNIEnv*, jobject, jclass, jmethodID, void*);       // 77
    jshort  (*CallNonvirtualShortMethodA)(JNIEnv*, jobject, jclass, jmethodID, void*);       // 78
    jint    (*CallNonvirtualIntMethod)(JNIEnv*, jobject, jclass, jmethodID, ...);            // 79
    jint    (*CallNonvirtualIntMethodV)(JNIEnv*, jobject, jclass, jmethodID, void*);         // 80
    jint    (*CallNonvirtualIntMethodA)(JNIEnv*, jobject, jclass, jmethodID, void*);         // 81
    jlong   (*CallNonvirtualLongMethod)(JNIEnv*, jobject, jclass, jmethodID, ...);           // 82
    jlong   (*CallNonvirtualLongMethodV)(JNIEnv*, jobject, jclass, jmethodID, void*);        // 83
    jlong   (*CallNonvirtualLongMethodA)(JNIEnv*, jobject, jclass, jmethodID, void*);        // 84
    jfloat  (*CallNonvirtualFloatMethod)(JNIEnv*, jobject, jclass, jmethodID, ...);          // 85
    jfloat  (*CallNonvirtualFloatMethodV)(JNIEnv*, jobject, jclass, jmethodID, void*);       // 86
    jfloat  (*CallNonvirtualFloatMethodA)(JNIEnv*, jobject, jclass, jmethodID, void*);       // 87
    jdouble (*CallNonvirtualDoubleMethod)(JNIEnv*, jobject, jclass, jmethodID, ...);         // 88
    jdouble (*CallNonvirtualDoubleMethodV)(JNIEnv*, jobject, jclass, jmethodID, void*);      // 89
    jdouble (*CallNonvirtualDoubleMethodA)(JNIEnv*, jobject, jclass, jmethodID, void*);      // 90
    void    (*CallNonvirtualVoidMethod)(JNIEnv*, jobject, jclass, jmethodID, ...);           // 91
    void    (*CallNonvirtualVoidMethodV)(JNIEnv*, jobject, jclass, jmethodID, void*);        // 92
    void    (*CallNonvirtualVoidMethodA)(JNIEnv*, jobject, jclass, jmethodID, void*);        // 93
    jfieldID (*GetFieldID)(JNIEnv*, jclass, const char*, const char*);                       // 94
    jobject (*GetObjectField)(JNIEnv*, jobject, jfieldID);                                   // 95
    jboolean (*GetBooleanField)(JNIEnv*, jobject, jfieldID);                                 // 96
    jbyte   (*GetByteField)(JNIEnv*, jobject, jfieldID);                                     // 97
    jchar   (*GetCharField)(JNIEnv*, jobject, jfieldID);                                     // 98
    jshort  (*GetShortField)(JNIEnv*, jobject, jfieldID);                                    // 99
    jint    (*GetIntField)(JNIEnv*, jobject, jfieldID);                                      // 100
    jlong   (*GetLongField)(JNIEnv*, jobject, jfieldID);                                     // 101
    jfloat  (*GetFloatField)(JNIEnv*, jobject, jfieldID);                                    // 102
    jdouble (*GetDoubleField)(JNIEnv*, jobject, jfieldID);                                   // 103
    void    (*SetObjectField)(JNIEnv*, jobject, jfieldID, jobject);                          // 104
    void    (*SetBooleanField)(JNIEnv*, jobject, jfieldID, jboolean);                        // 105
    void    (*SetByteField)(JNIEnv*, jobject, jfieldID, jbyte);                              // 106
    void    (*SetCharField)(JNIEnv*, jobject, jfieldID, jchar);                              // 107
    void    (*SetShortField)(JNIEnv*, jobject, jfieldID, jshort);                            // 108
    void    (*SetIntField)(JNIEnv*, jobject, jfieldID, jint);                                // 109
    void    (*SetLongField)(JNIEnv*, jobject, jfieldID, jlong);                              // 110
    void    (*SetFloatField)(JNIEnv*, jobject, jfieldID, jfloat);                            // 111
    void    (*SetDoubleField)(JNIEnv*, jobject, jfieldID, jdouble);                          // 112
    jmethodID (*GetStaticMethodID)(JNIEnv*, jclass, const char*, const char*);               // 113
    jobject (*CallStaticObjectMethod)(JNIEnv*, jclass, jmethodID, ...);                      // 114
    jobject (*CallStaticObjectMethodV)(JNIEnv*, jclass, jmethodID, void*);                   // 115
    jobject (*CallStaticObjectMethodA)(JNIEnv*, jclass, jmethodID, void*);                   // 116
    jboolean (*CallStaticBooleanMethod)(JNIEnv*, jclass, jmethodID, ...);                    // 117
    jboolean (*CallStaticBooleanMethodV)(JNIEnv*, jclass, jmethodID, void*);                 // 118
    jboolean (*CallStaticBooleanMethodA)(JNIEnv*, jclass, jmethodID, void*);                 // 119
    jbyte   (*CallStaticByteMethod)(JNIEnv*, jclass, jmethodID, ...);                        // 120
    jbyte   (*CallStaticByteMethodV)(JNIEnv*, jclass, jmethodID, void*);                     // 121
    jbyte   (*CallStaticByteMethodA)(JNIEnv*, jclass, jmethodID, void*);                     // 122
    jchar   (*CallStaticCharMethod)(JNIEnv*, jclass, jmethodID, ...);                        // 123
    jchar   (*CallStaticCharMethodV)(JNIEnv*, jclass, jmethodID, void*);                     // 124
    jchar   (*CallStaticCharMethodA)(JNIEnv*, jclass, jmethodID, void*);                     // 125
    jshort  (*CallStaticShortMethod)(JNIEnv*, jclass, jmethodID, ...);                       // 126
    jshort  (*CallStaticShortMethodV)(JNIEnv*, jclass, jmethodID, void*);                    // 127
    jshort  (*CallStaticShortMethodA)(JNIEnv*, jclass, jmethodID, void*);                    // 128
    jint    (*CallStaticIntMethod)(JNIEnv*, jclass, jmethodID, ...);                         // 129
    jint    (*CallStaticIntMethodV)(JNIEnv*, jclass, jmethodID, void*);                      // 130
    jint    (*CallStaticIntMethodA)(JNIEnv*, jclass, jmethodID, void*);                      // 131
    jlong   (*CallStaticLongMethod)(JNIEnv*, jclass, jmethodID, ...);                        // 132
    jlong   (*CallStaticLongMethodV)(JNIEnv*, jclass, jmethodID, void*);                     // 133
    jlong   (*CallStaticLongMethodA)(JNIEnv*, jclass, jmethodID, void*);                     // 134
    jfloat  (*CallStaticFloatMethod)(JNIEnv*, jclass, jmethodID, ...);                       // 135
    jfloat  (*CallStaticFloatMethodV)(JNIEnv*, jclass, jmethodID, void*);                    // 136
    jfloat  (*CallStaticFloatMethodA)(JNIEnv*, jclass, jmethodID, void*);                    // 137
    jdouble (*CallStaticDoubleMethod)(JNIEnv*, jclass, jmethodID, ...);                      // 138
    jdouble (*CallStaticDoubleMethodV)(JNIEnv*, jclass, jmethodID, void*);                   // 139
    jdouble (*CallStaticDoubleMethodA)(JNIEnv*, jclass, jmethodID, void*);                   // 140
    void    (*CallStaticVoidMethod)(JNIEnv*, jclass, jmethodID, ...);                        // 141
    void    (*CallStaticVoidMethodV)(JNIEnv*, jclass, jmethodID, void*);                     // 142
    void    (*CallStaticVoidMethodA)(JNIEnv*, jclass, jmethodID, void*);                     // 143
    jfieldID (*GetStaticFieldID)(JNIEnv*, jclass, const char*, const char*);                  // 144
    jobject (*GetStaticObjectField)(JNIEnv*, jclass, jfieldID);                              // 145
    jboolean (*GetStaticBooleanField)(JNIEnv*, jclass, jfieldID);                            // 146
    jbyte   (*GetStaticByteField)(JNIEnv*, jclass, jfieldID);                                // 147
    jchar   (*GetStaticCharField)(JNIEnv*, jclass, jfieldID);                                // 148
    jshort  (*GetStaticShortField)(JNIEnv*, jclass, jfieldID);                               // 149
    jint    (*GetStaticIntField)(JNIEnv*, jclass, jfieldID);                                 // 150
    jlong   (*GetStaticLongField)(JNIEnv*, jclass, jfieldID);                                // 151
    jfloat  (*GetStaticFloatField)(JNIEnv*, jclass, jfieldID);                               // 152
    jdouble (*GetStaticDoubleField)(JNIEnv*, jclass, jfieldID);                              // 153
    void    (*SetStaticObjectField)(JNIEnv*, jclass, jfieldID, jobject);                     // 154
    void    (*SetStaticBooleanField)(JNIEnv*, jclass, jfieldID, jboolean);                   // 155
    void    (*SetStaticByteField)(JNIEnv*, jclass, jfieldID, jbyte);                         // 156
    void    (*SetStaticCharField)(JNIEnv*, jclass, jfieldID, jchar);                         // 157
    void    (*SetStaticShortField)(JNIEnv*, jclass, jfieldID, jshort);                       // 158
    void    (*SetStaticIntField)(JNIEnv*, jclass, jfieldID, jint);                           // 159
    void    (*SetStaticLongField)(JNIEnv*, jclass, jfieldID, jlong);                         // 160
    void    (*SetStaticFloatField)(JNIEnv*, jclass, jfieldID, jfloat);                       // 161
    void    (*SetStaticDoubleField)(JNIEnv*, jclass, jfieldID, jdouble);                     // 162
    jstring (*NewString)(JNIEnv*, const jchar*, jsize);                                      // 163
    jsize   (*GetStringLength)(JNIEnv*, jstring);                                            // 164
    const jchar* (*GetStringChars)(JNIEnv*, jstring, jboolean*);                             // 165
    void    (*ReleaseStringChars)(JNIEnv*, jstring, const jchar*);                           // 166
    jstring (*NewStringUTF)(JNIEnv*, const char*);                                           // 167
    jsize   (*GetStringUTFLength)(JNIEnv*, jstring);                                         // 168
    const char* (*GetStringUTFChars)(JNIEnv*, jstring, jboolean*);                           // 169
    void    (*ReleaseStringUTFChars)(JNIEnv*, jstring, const char*);                         // 170
    jsize   (*GetArrayLength)(JNIEnv*, jarray);                                              // 171
    jobjectArray (*NewObjectArray)(JNIEnv*, jsize, jclass, jobject);                         // 172
    jobject (*GetObjectArrayElement)(JNIEnv*, jobjectArray, jsize);                          // 173
    void    (*SetObjectArrayElement)(JNIEnv*, jobjectArray, jsize, jobject);                  // 174
    jarray  (*NewBooleanArray)(JNIEnv*, jsize);                                              // 175
    jarray  (*NewByteArray)(JNIEnv*, jsize);                                                 // 176
    jarray  (*NewCharArray)(JNIEnv*, jsize);                                                 // 177
    jarray  (*NewShortArray)(JNIEnv*, jsize);                                                // 178
    jarray  (*NewIntArray)(JNIEnv*, jsize);                                                  // 179
    jarray  (*NewLongArray)(JNIEnv*, jsize);                                                 // 180
    jarray  (*NewFloatArray)(JNIEnv*, jsize);                                                // 181
    jarray  (*NewDoubleArray)(JNIEnv*, jsize);                                               // 182
    jboolean* (*GetBooleanArrayElements)(JNIEnv*, jarray, jboolean*);                        // 183
    jbyte*  (*GetByteArrayElements)(JNIEnv*, jarray, jboolean*);                             // 184
    jchar*  (*GetCharArrayElements)(JNIEnv*, jarray, jboolean*);                             // 185
    jshort* (*GetShortArrayElements)(JNIEnv*, jarray, jboolean*);                            // 186
    jint*   (*GetIntArrayElements)(JNIEnv*, jarray, jboolean*);                              // 187
    jlong*  (*GetLongArrayElements)(JNIEnv*, jarray, jboolean*);                             // 188
    jfloat* (*GetFloatArrayElements)(JNIEnv*, jarray, jboolean*);                            // 189
    jdouble* (*GetDoubleArrayElements)(JNIEnv*, jarray, jboolean*);                          // 190
    void    (*ReleaseBooleanArrayElements)(JNIEnv*, jarray, jboolean*, jint);                 // 191
    void    (*ReleaseByteArrayElements)(JNIEnv*, jarray, jbyte*, jint);                      // 192
    void    (*ReleaseCharArrayElements)(JNIEnv*, jarray, jchar*, jint);                      // 193
    void    (*ReleaseShortArrayElements)(JNIEnv*, jarray, jshort*, jint);                    // 194
    void    (*ReleaseIntArrayElements)(JNIEnv*, jarray, jint*, jint);                        // 195
    void    (*ReleaseLongArrayElements)(JNIEnv*, jarray, jlong*, jint);                      // 196
    void    (*ReleaseFloatArrayElements)(JNIEnv*, jarray, jfloat*, jint);                    // 197
    void    (*ReleaseDoubleArrayElements)(JNIEnv*, jarray, jdouble*, jint);                  // 198
    void    (*GetBooleanArrayRegion)(JNIEnv*, jarray, jsize, jsize, jboolean*);              // 199
    void    (*GetByteArrayRegion)(JNIEnv*, jarray, jsize, jsize, jbyte*);                    // 200
    void    (*GetCharArrayRegion)(JNIEnv*, jarray, jsize, jsize, jchar*);                    // 201
    void    (*GetShortArrayRegion)(JNIEnv*, jarray, jsize, jsize, jshort*);                  // 202
    void    (*GetIntArrayRegion)(JNIEnv*, jarray, jsize, jsize, jint*);                      // 203
    void    (*GetLongArrayRegion)(JNIEnv*, jarray, jsize, jsize, jlong*);                    // 204
    void    (*GetFloatArrayRegion)(JNIEnv*, jarray, jsize, jsize, jfloat*);                  // 205
    void    (*GetDoubleArrayRegion)(JNIEnv*, jarray, jsize, jsize, jdouble*);                // 206
    void    (*SetBooleanArrayRegion)(JNIEnv*, jarray, jsize, jsize, const jboolean*);        // 207
    void    (*SetByteArrayRegion)(JNIEnv*, jarray, jsize, jsize, const jbyte*);              // 208
    void    (*SetCharArrayRegion)(JNIEnv*, jarray, jsize, jsize, const jchar*);              // 209
    void    (*SetShortArrayRegion)(JNIEnv*, jarray, jsize, jsize, const jshort*);            // 210
    void    (*SetIntArrayRegion)(JNIEnv*, jarray, jsize, jsize, const jint*);                // 211
    void    (*SetLongArrayRegion)(JNIEnv*, jarray, jsize, jsize, const jlong*);              // 212
    void    (*SetFloatArrayRegion)(JNIEnv*, jarray, jsize, jsize, const jfloat*);            // 213
    void    (*SetDoubleArrayRegion)(JNIEnv*, jarray, jsize, jsize, const jdouble*);          // 214
    jint    (*RegisterNatives)(JNIEnv*, jclass, void*, jint);                                // 215
    jint    (*UnregisterNatives)(JNIEnv*, jclass);                                           // 216
    jint    (*MonitorEnter)(JNIEnv*, jobject);                                               // 217
    jint    (*MonitorExit)(JNIEnv*, jobject);                                                // 218
    jint    (*GetJavaVM)(JNIEnv*, JavaVM**);                                                 // 219
    void    (*GetStringRegion)(JNIEnv*, jstring, jsize, jsize, jchar*);                      // 220
    void    (*GetStringUTFRegion)(JNIEnv*, jstring, jsize, jsize, char*);                    // 221
    void*   (*GetPrimitiveArrayCritical)(JNIEnv*, jarray, jboolean*);                        // 222
    void    (*ReleasePrimitiveArrayCritical)(JNIEnv*, jarray, void*, jint);                   // 223
    const jchar* (*GetStringCritical)(JNIEnv*, jstring, jboolean*);                          // 224
    void    (*ReleaseStringCritical)(JNIEnv*, jstring, const jchar*);                        // 225
    jweak   (*NewWeakGlobalRef)(JNIEnv*, jobject);                                           // 226
    void    (*DeleteWeakGlobalRef)(JNIEnv*, jweak);                                          // 227
    jboolean (*ExceptionCheck)(JNIEnv*);                                                     // 228
    jobject (*NewDirectByteBuffer)(JNIEnv*, void*, jlong);                                   // 229
    void*   (*GetDirectBufferAddress)(JNIEnv*, jobject);                                     // 230
    jlong   (*GetDirectBufferCapacity)(JNIEnv*, jobject);                                    // 231
    jint    (*GetObjectRefType)(JNIEnv*, jobject);                                           // 232
};

struct JNIInvokeInterface_ {
    void* reserved0;
    void* reserved1;
    void* reserved2;
    jint (*DestroyJavaVM)(JavaVM*);                                                          // 3
    jint (*AttachCurrentThread)(JavaVM*, void**, void*);                                      // 4
    jint (*DetachCurrentThread)(JavaVM*);                                                     // 5
    jint (*GetEnv)(JavaVM*, void**, jint);                                                    // 6
    jint (*AttachCurrentThreadAsDaemon)(JavaVM*, void**, void*);                              // 7
};

inline JNINativeInterface_* jni_env(JNIEnv* env) {
    return *reinterpret_cast<JNINativeInterface_**>(env);
}

inline JNIInvokeInterface_* jni_vm(JavaVM* vm) {
    return *reinterpret_cast<JNIInvokeInterface_**>(vm);
}
