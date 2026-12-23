#include "StdAfx.h"
#include "JNIHelpers.h"


namespace
{
    // cached refs for later callbacks
    JavaVM* g_vm = nullptr;
}


template<typename T>
T JavaString::ToUtf8Worker(JNIEnv& env, const jstring jsText)
{
    const char* utf8_chars = ( jsText != nullptr ) ? env.GetStringUTFChars(jsText, nullptr) :
                                                     nullptr;

    if( utf8_chars == nullptr )
        return T();

    std::string utf8_result = utf8_chars;
    env.ReleaseStringUTFChars(jsText, utf8_chars);
    return utf8_result;
}


std::string JavaString::ToUtf8(JNIEnv& env, const jstring jsText)
{
    return ToUtf8Worker<std::string>(env, jsText);
}


std::optional<std::string> JavaString::ToOptionalUtf8(JNIEnv& env, const jstring jsText)
{
    return ToUtf8Worker<std::optional<std::string>>(env, jsText);
}


SharableString JavaString::ToSharableString(JNIEnv& env, const jstring jsText)
{
    if( jsText != nullptr )
        return ToUtf8(env, jsText);

    return SharableString();
}


template<typename T>
jstring JavaString::ToJava(JNIEnv& env, const T& text_or_sharable_string)
{
    if constexpr(IsPointer<T>())
    {
        if( text_or_sharable_string != nullptr )
            return ToJava(env, *text_or_sharable_string);

        return nullptr;
    }

    else if constexpr(cs::is_optional<T>())
    {
        if( text_or_sharable_string.has_value() )
            return ToJava(env, *text_or_sharable_string);

        return nullptr;
    }

    else if constexpr(std::is_same_v<T, SharableString>)
    {
        if( text_or_sharable_string.IsSet() )
            return ToJava(env, *text_or_sharable_string);

        return nullptr;
    }

    else
    {
        return env.NewStringUTF(text_or_sharable_string.c_str());
    }
}

template jstring JavaString::ToJava(JNIEnv& env, const std::string& text_or_sharable_string);
template jstring JavaString::ToJava(JNIEnv& env, const std::string* const& text_or_sharable_string);
template jstring JavaString::ToJava(JNIEnv& env, std::string* const& text_or_sharable_string);
template jstring JavaString::ToJava(JNIEnv& env, const std::optional<std::string>& text_or_sharable_string);
template jstring JavaString::ToJava(JNIEnv& env, const SharableString& text_or_sharable_string);
template jstring JavaString::ToJava(JNIEnv& env, const cs::string_view_sz& text_or_sharable_string);


jstring WideToJava(JNIEnv* const pEnv, const wchar_t* const text, const size_t length)
{
    if( length == 0 )
        return pEnv->NewString(nullptr, 0);

    ASSERT(text != nullptr);

    if constexpr(sizeof(wchar_t) != sizeof(jchar))
    {
        // this code executes if jchar doesn't match wchar_t of 2 bytes
        auto pc = std::make_unique_for_overwrite<jchar[]>(length + 1);

        // need to iterate through the buffer transcopying the bytes from
        // the wide array into the jc array
        for( size_t i = 0; i < length; ++i )
        {
            // discards two bytes in the resultant string
            pc[i] = text[i];
        }

        pc[length] = 0;

        return pEnv->NewString(pc.get(), length);
    }

    else
    {
        // wchar and jchar are the same size, just copy the string
        return pEnv->NewString((const jchar*)text, length);
    }
}


std::wstring JavaToWSZ(JNIEnv* pEnv, const jstring jStr)
{
    std::wstring str;

    int len = ( jStr != nullptr ) ? pEnv->GetStringLength(jStr) : 0;

    if( len > 0 )
    {
        const jchar* jStrItrBegin = pEnv->GetStringChars(jStr, nullptr);

        if( jStrItrBegin != nullptr )
        {
            str.resize(len);

            const jchar* jStrItr = jStrItrBegin;
            wchar_t* str_itr = str.data();

            for( int i = 0; i < len; ++i, ++jStrItr, ++str_itr )
                *str_itr = (wchar_t)*jStrItr;

            pEnv->ReleaseStringChars(jStr, jStrItrBegin);
        }
    }

    return str;
}


std::optional<std::wstring> JavaToOptionalWSZ(JNIEnv* pEnv, const jstring jStr)
{
    if( jStr != nullptr )
        return JavaToWSZ(pEnv, jStr);

    return std::nullopt;
}


std::string getStackTrace(JNIEnv* pEnv, jthrowable exception)
{
    JNIReferences::scoped_local_ref<jclass> stringWriterClass(pEnv, pEnv->FindClass("java/io/StringWriter"));
    if (stringWriterClass.get() == NULL) {
        return std::string();
    }
    jmethodID stringWriterCtor = pEnv->GetMethodID(stringWriterClass.get(), "<init>", "()V");
    jmethodID stringWriterToStringMethod =
            pEnv->GetMethodID(stringWriterClass.get(), "toString", "()Ljava/lang/String;");
    JNIReferences::scoped_local_ref<jclass> printWriterClass(pEnv, pEnv->FindClass("java/io/PrintWriter"));
    if (printWriterClass.get() == NULL) {
        return std::string();
    }
    jmethodID printWriterCtor =
            pEnv->GetMethodID(printWriterClass.get(), "<init>", "(Ljava/io/Writer;)V");
    JNIReferences::scoped_local_ref<jobject> stringWriter(pEnv,
            pEnv->NewObject(stringWriterClass.get(), stringWriterCtor));
    if (stringWriter.get() == NULL) {
        return std::string();
    }
    JNIReferences::scoped_local_ref<jobject> printWriter(pEnv,
            pEnv->NewObject(printWriterClass.get(), printWriterCtor, stringWriter.get()));
    if (printWriter.get() == NULL) {
        return std::string();
    }
    JNIReferences::scoped_local_ref<jclass> exceptionClass(pEnv, pEnv->GetObjectClass(exception)); // can't fail
    jmethodID printStackTraceMethod =
            pEnv->GetMethodID(exceptionClass.get(), "printStackTrace", "(Ljava/io/PrintWriter;)V");
    pEnv->CallVoidMethod(exception, printStackTraceMethod, printWriter.get());
    if (pEnv->ExceptionCheck()) {
        return std::string();
    }
    JNIReferences::scoped_local_ref<jstring> messageStr(pEnv,
            (jstring) pEnv->CallObjectMethod(stringWriter.get(), stringWriterToStringMethod));

    return JavaString::ToUtf8(*pEnv, messageStr.get());
}


std::string exceptionToString(JNIEnv* pEnv, jthrowable exception, const bool include_class_name/* = true*/)
{
    std::string exception_message;

    jclass exceptionclass = pEnv->GetObjectClass(exception);

    if( include_class_name )
    {
        jmethodID getclass = pEnv->GetMethodID(exceptionclass, "getClass", "()Ljava/lang/Class;");
        jobject classObj = pEnv->CallObjectMethod(exception, getclass);
        jclass classClass = pEnv->GetObjectClass(classObj);
        jmethodID getName = pEnv->GetMethodID(classClass, "getName", "()Ljava/lang/String;");

        jstring jexceptionName = (jstring)pEnv->CallObjectMethod(classObj, getName);

        exception_message = JavaString::ToUtf8(*pEnv, jexceptionName);
        exception_message.append(": ");

        pEnv->DeleteLocalRef(jexceptionName);
        pEnv->DeleteLocalRef(classClass);
        pEnv->DeleteLocalRef(classObj);
    }

    jmethodID getMessage = pEnv->GetMethodID(exceptionclass, "getMessage", "()Ljava/lang/String;");
    jstring jMessage = (jstring)pEnv->CallObjectMethod(exception, getMessage);

    exception_message.append(JavaString::ToUtf8(*pEnv, jMessage));

    pEnv->DeleteLocalRef(jMessage);
    pEnv->DeleteLocalRef(exceptionclass);

    return exception_message;
}


void logException(JNIEnv* pEnv, int priority, const char* tag, jthrowable exception)
{
    std::string trace(getStackTrace(pEnv, exception));
    __android_log_write(priority, tag, trace.c_str());
}


JNIEnv* GetJNIEnvForCurrentThread()
{
    ASSERT(g_vm != nullptr);

    JNIEnv* env = nullptr;

    const jint result = g_vm->GetEnv(reinterpret_cast<void**>(&env), JNI_VERSION_1_6);
    ASSERT(result == JNI_OK);

    return env;
}


std::map<std::string, std::string> JavaBundleToMap(JNIEnv* env, jobject jbundle)
{
    std::map<std::string, std::string> map;

    JNIReferences::scoped_local_ref<jobject> jbundle_keys(env, env->CallObjectMethod(jbundle, JNIReferences::methodBundleKeySet));
    JNIReferences::scoped_local_ref<jobject> jbundle_key_iterator(env, env->CallObjectMethod(jbundle_keys.get(), JNIReferences::methodSetIterator));

    while( env->CallBooleanMethod(jbundle_key_iterator.get(), JNIReferences::methodIteratorHasNext) )
    {
        JNIReferences::scoped_local_ref<jstring> jkey(env, (jstring) env->CallObjectMethod(jbundle_key_iterator.get(), JNIReferences::methodIteratorNext));
        std::string key = JavaString::ToUtf8(*env, jkey.get());

        JNIReferences::scoped_local_ref<jobject> jvalue(env, (jstring) env->CallObjectMethod(jbundle, JNIReferences::methodBundleGet, jkey.get()));

        if( jvalue.get() == nullptr )
        {
            map.try_emplace(std::move(key), std::string());
        }

        else
        {
            jclass value_class = env->GetObjectClass(jvalue.get());
            jmethodID methodToString = env->GetMethodID(value_class, "toString", "()Ljava/lang/String;");
            JNIReferences::scoped_local_ref<jstring> jstring_value(env, (jstring) env->CallObjectMethod(jvalue.get(), methodToString));

            map.try_emplace(std::move(key), JavaString::ToUtf8(*env, jstring_value.get()));
        }
    }

    return map;
}



namespace JNIReferences
{
    jclass classString;

    jclass classDouble;
    jmethodID methodDoubleConstructor;

    jclass classInteger;
    jmethodID methodIntegerConstructor;

    jclass classBoolean;
    jmethodID methodBooleanConstructor;
    jmethodID methodBoolean_booleanValue;

    jclass classArrayList;
    jmethodID methodArrayListConstructor;
    jmethodID methodListSize;
    jmethodID methodListGet;
    jmethodID methodListAdd;

    jclass classIterator;
    jmethodID methodIteratorHasNext;
    jmethodID methodIteratorNext;

    jclass classSet;
    jmethodID methodSetIterator;

    jclass classHashMap;
    jmethodID methodHashMapConstructor;
    jmethodID methodHashMapPut;

    jclass classBundle;
    jmethodID methodBundleConstructor;
    jmethodID methodBundlePutString;
    jmethodID methodBundlePutDouble;
    jmethodID methodBundlePutInt;
    jmethodID methodBundlePutBoolean;
    jmethodID methodBundlePutIntArray;
    jmethodID methodBundlePutParcelableArray;
    jmethodID methodBundleGet;
    jmethodID methodBundleKeySet;

    jclass classLatLng;
    jmethodID methodLatLngConstructor;
    jfieldID fieldLatLngLatitude;
    jfieldID fieldLatLngLongitude;

    jclass classLatLngBounds;
    jmethodID methodLatLngBoundsConstructor;

    jclass classPffStartModeParameter;
    jmethodID methodPffStartModeParameterConstructor;
    jfieldID fieldPffStartModeParameterAction;
    jfieldID fieldPffStartModeParameterModifyCasePosition;

    jclass classActionInvokerListener;
    jmethodID methodActionInvokerListener_onGetDisplayOptions;
    jmethodID methodActionInvokerListener_onSetDisplayOptions;
    jmethodID methodActionInvokerListener_onSetWebViewOptions;
    jmethodID methodActionInvokerListener_onClose;
    jmethodID methodActionInvokerListener_onEngineProgramControlExecuted;
    jmethodID methodActionInvokerListener_onPostWebMessage;
    jmethodID methodActionInvokerListener_onConsoleLog;

    jclass classActionInvokerActivityResult;
    jmethodID methodActionInvokerActivityResultConstructor;

    jclass classVirtualFile;
    jmethodID methodVirtualFileConstructor;

    jclass classBluetoothObexTransport;
    jmethodID methodBluetoothObexTransportConstructor;
    jmethodID methodBluetoothObexTransportRead;
    jmethodID methodBluetoothObexTransportWrite;
    jmethodID methodBluetoothObexTransportClose;

    jclass classAndroidHttpConnection;
    jmethodID methodAndroidHttpConnectionConstructor;
    jmethodID methodAndroidHttpConnectionRequest;
    jmethodID methodAndroidHttpConnectionSetListener;

    jclass classHttpResponse;
    jmethodID methodHttpResponseGetHttpStatus;
    jmethodID methodHttpResponseGetBody;
    jmethodID methodHttpResponseGetHeaders;
    jmethodID methodHttpResponseClose;

    jclass classInputStream;
    jmethodID methodInputStreamRead;
    jmethodID methodInputStreamClose;

    jclass classOStreamWrapper;
    jmethodID methodOStreamWrapperConstructor;
    jfieldID fieldOStreamWrapperNativeOStream;

    jclass classIStreamWrapper;
    jmethodID methodIStreamWrapperConstructor;
    jfieldID fieldIStreamWrapperNativeIStream;

    jclass classSyncListenerWrapper;
    jmethodID methodSyncListenerWrapperConstructor;
    jfieldID fieldSyncListenerWrapperNativeListener;

    jclass classAndroidFtpConnection;
    jmethodID methodAndroidFtpConnectionConstructor;
    jmethodID methodAndroidFtpConnectionConnect;
    jmethodID methodAndroidFtpConnectionDisconnect;
    jmethodID methodAndroidFtpConnectionDownload;
    jmethodID methodAndroidFtpConnectionUpload;
    jmethodID methodAndroidFtpConnectionUploadStream;
    jmethodID methodAndroidFtpConnectionGetDirectoryListing;
    jmethodID methodAndroidFtpConnectionSetListener;
    jmethodID methodAndroidFtpConnectionGetLastModifiedTime;

    jclass classFileInfo;
    jmethodID methodFileInfoGetName;
    jmethodID methodFileInfoGetIsDirectory;
    jmethodID methodFileInfoGetSize;
    jmethodID methodFileInfoGetLastModifiedTimeSeconds;

    jclass classApplicationInterface;
    jmethodID methodApplicationInterfaceRefreshNotes;
    jmethodID methodApplicationInterfaceDisplayCSHtmlDlg;
    jmethodID methodApplicationInterfaceDisplayHtmlDialogFunctionDlg;
    jmethodID methodApplicationInterfaceShowModalDialog;
    jmethodID methodApplicationInterfaceExecsystem;
    jmethodID methodApplicationInterfaceChoiceDialog;
    jmethodID methodApplicationInterfaceErrmsg;
    jmethodID methodApplicationInterfaceEditnote;
    jmethodID methodApplicationInterfaceGpsOpen;
    jmethodID methodApplicationInterfaceGpsClose;
    jmethodID methodApplicationInterfaceGpsRead;
    jmethodID methodApplicationInterfaceGpsReadLast;
    jmethodID methodApplicationInterfaceGpsReadInteractive;
    jmethodID methodApplicationInterfaceUserbar;
    jmethodID methodApplicationInterfaceShow;
    jmethodID methodApplicationInterfaceSelect;
    jmethodID methodApplicationInterfaceExecPFF;
    jmethodID methodApplicationInterfaceGetDeviceID;
    jmethodID methodApplicationInterfaceGetMaxDisplaySize;
    jmethodID methodApplicationInterfaceGetMediaFilePaths;
    jmethodID methodApplicationInterfaceIsNetworkConnected;
    jmethodID methodApplicationInterfacePrompt;
    jmethodID methodApplicationInterfaceGetProperty;
    jmethodID methodApplicationInterfaceSetProperty;
    jmethodID methodApplicationInterfaceShowProgressDialog;
    jmethodID methodApplicationInterfaceHideProgressDialog;
    jmethodID methodApplicationInterfaceUpdateProgressDialog;
    jmethodID methodApplicationInterfaceChooseBluetoothDevice;
    jmethodID methodApplicationInterfaceAuthorizeDropbox;
    jmethodID methodApplicationInterfaceAuthorizeGoogleDrive;
    jmethodID methodApplicationInterfaceLoginDialog;
    jmethodID methodApplicationInterfaceStoreCredential;
    jmethodID methodApplicationInterfaceRetrieveCredential;
    jmethodID methodApplicationInterfaceParadataDriverManager;
    jmethodID methodApplicationInterfaceParadataDeviceQuery;
    jmethodID methodApplicationInterfaceGetLocaleLanguage;
    jmethodID methodApplicationInterfaceViewFile;
    jmethodID methodApplicationInterfaceViewWebPageWithJavaScriptInterface;
    jmethodID methodApplicationInterfaceMediaScanFiles;
    jmethodID methodApplicationInterfaceCreateSharableUri;
    jmethodID methodApplicationInterfaceFileCopySharableUri;
    jmethodID methodApplicationInterfaceGetPassword;
    jmethodID methodApplicationInterfaceBarcodeRead;
    jmethodID methodApplicationInterfaceRunSystemApp;
    jmethodID methodApplicationInterfaceAudioPlay;
    jmethodID methodApplicationInterfaceAudioStartRecording;
    jmethodID methodApplicationInterfaceAudioStopRecording;
    jmethodID methodApplicationInterfaceAudioRecordInteractive;
    jmethodID methodApplicationInterfaceImageTakePhoto;
    jmethodID methodApplicationInterfaceImageCaptureSignature;
    jmethodID methodApplicationInterfaceLaunchHtmlMap;
    jmethodID methodApplicationInterfaceGeometryTracePolygon;
    jmethodID methodApplicationInterfaceGeometryWalkPolygon;
    jmethodID methodApplicationInterfaceClipboardGetText;
    jmethodID methodApplicationInterfaceClipboardPutText;
    jmethodID methodApplicationInterfaceCreatePinShortcut;
    jmethodID methodApplicationInterfaceShowSelectDocumentDialog;

    jclass classValuePair;
    jmethodID classValuePairConstructor;

    jclass classCaseTreeNode;
    jmethodID methodCaseTreeNodeConstructor;
    jmethodID methodCaseTreeNodeAddChild;

    jclass classCaseTreeUpdate;
    jmethodID methodCaseTreeUpdateConstructor;

    jclass classUuid;
    jmethodID methodUuidConstructor;

    jclass classFieldNote;
    jmethodID classFieldNoteConstructor;

    jclass classAndroidBluetoothAdapter;
    jmethodID methodAndroidBluetoothAdapterCreate;
    jmethodID methodAndroidBluetoothAdapterConnectToRemoteDevice;
    jmethodID methodAndroidBluetoothAdapterAcceptConnection;
    jmethodID methodAndroidBluetoothAdapterEnable;
    jmethodID methodAndroidBluetoothAdapterDisable;
    jmethodID methodAndroidBluetoothAdapterIsEnabled;
    jmethodID methodAndroidBluetoothAdapterGetName;
    jmethodID methodAndroidBluetoothAdapterSetName;

    jclass classCaseSummary;
    jmethodID methodCaseSummaryConstructor;

    jclass classDeploymentPackage;
    jmethodID methodDeploymentPackageConstructor;
    jmethodID methodDeploymentPackageGetName;
    jmethodID methodDeploymentPackageGetDescription;
    jmethodID methodDeploymentPackageGetBuildTime;

    jclass classDate;
    jmethodID methodDateConstructorLong;
    jmethodID methodDateGetTime;

    jclass classCDEField;
    jmethodID methodCDEFieldConstructor;

    jclass classAndroidMapUI;
    jmethodID methodAndroidMapUIConstructor;
    jmethodID methodAndroidMapUIShow;
    jmethodID methodAndroidMapUIHide;
    jmethodID methodAndroidMapUISaveSnapshot;
    jmethodID methodAndroidMapUIWaitForEvent;
    jmethodID methodAndroidMapUIAddMarker;
    jmethodID methodAndroidMapUIRemoveMarker;
    jmethodID methodAndroidMapUIClearMarkers;
    jmethodID methodAndroidMapUISetMarkerImage;
    jmethodID methodAndroidMapUISetMarkerText;
    jmethodID methodAndroidMapUISetMarkerOnClick;
    jmethodID methodAndroidMapUISetMarkerOnClickInfoWindow;
    jmethodID methodAndroidMapUISetMarkerOnDrag;
    jmethodID methodAndroidMapUISetMarkerDescription;
    jmethodID methodAndroidMapUISetMarkerLocation;
    jmethodID methodAndroidMapUIGetMarkerLocation;
    jmethodID methodAndroidMapUIAddImageButton;
    jmethodID methodAndroidMapUIAddTextButton;
    jmethodID methodAndroidMapUIRemoveButton;
    jmethodID methodAndroidMapUIClearButtons;
    jmethodID methodAndroidMapUIClear;
    jmethodID methodAndroidMapUISetBaseMap;
    jmethodID methodAndroidMapUISetShowCompass;
    jmethodID methodAndroidMapUISetShowCurrentLocation;
    jmethodID methodAndroidMapUISetTitle;
    jmethodID methodAndroidMapUIZoomToPoint;
    jmethodID methodAndroidMapUIZoomToBounds;
    jmethodID methodAndroidMapUISetCamera;
    jmethodID methodAndroidMapUIAddGeometry;
    jmethodID methodAndroidMapUIRemoveGeometry;
    jmethodID methodAndroidMapUIClearGeometry;

    jclass classMapEvent;
    jfieldID fieldMapEventEventCode;
    jmethodID methodMapEventGetMarkerId;
    jfieldID fieldMapEventCallbackId;
    jfieldID fieldMapEventLatitude;
    jfieldID fieldMapEventLongitude;
    jfieldID fieldMapEventCameraPosition;

    jclass classMapCameraPosition;
    jmethodID methodMapCameraPositionConstructor;
    jfieldID fieldMapCameraPositionLatitude;
    jfieldID fieldMapCameraPositionLongitude;
    jfieldID fieldMapCameraPositionZoom;
    jfieldID fieldMapCameraPositionBearing;

    jclass classHtmlMapActivity;
    jmethodID methodHtmlMapActivityHandleRequest;

    jclass classAppMappingOptions;
    jmethodID methodAppMappingOptionsConstructor;

    jclass classBaseMapSelection;
    jmethodID methodBaseMapSelectionConstructor;

    jclass classGeoJsonFeatureCollection;
    jmethodID methodGeoJsonFeatureCollectionConstructor;

    jclass classGeoJsonFeature;
    jmethodID methodGeoJsonFeatureConstructor;

    jclass classGeoJsonPoint;
    jmethodID methodGeoJsonPointConstructor;

    jclass classGeoJsonMultiPoint;
    jmethodID methodGeoJsonMultiPointConstructor;

    jclass classGeoJsonLineString;
    jmethodID methodGeoJsonLineStringConstructor;

    jclass classGeoJsonMultiLineString;
    jmethodID methodGeoJsonMultiLineStringConstructor;

    jclass classGeoJsonPolygon;
    jmethodID methodGeoJsonPolygonConstructor;

    jclass classGeoJsonMultiPolygon;
    jmethodID methodGeoJsonMultiPolygonConstructor;

    jclass classGeoJsonGeometryCollection;
    jmethodID methodGeoJsonGeometryCollectionConstructor;
}


// 20140210 adding a JNI_OnLoad function to improve performance by eliminating, for example, frequent FindClass lookups
jint JNI_OnLoad(JavaVM* const aVm, void* /*aReserved*/)
{
    // IMPORTANT NOTE: Because of the use of R8/ProGuard obfuscation and shrinking
    // in the release build, make sure that 'proguard-rules.pro' contains references
    // to added classes so that calls to JNIEnv::FindClass, JNIEnv::GetFieldID,
    // JNIEnv::GetMethodID, and JNIEnv::GetStaticMethodID succeed.

    // set OnLoadVerbose to true to log each FindClass / Get... call
    constexpr bool OnLoadVerbose = false;

    g_vm = aVm;

    JNIEnv* const env = GetJNIEnvForCurrentThread();

    if( env == nullptr )
        goto fail;

#define JNI_LOG(...) \
    if constexpr(OnLoadVerbose)                                                                  \
    {                                                                                            \
        __android_log_print(ANDROID_LOG_INFO, "JNI_OnLoad", "JNI_OnLoad: Finding " __VA_ARGS__); \
    }

#define JNI_SET_CLASS(jni_class, name)                                                                                        \
    {                                                                                                                         \
        JNI_LOG("class %s: %s", #jni_class, name)                                                                             \
        if( ( JNIReferences::jni_class = env->FindClass(name) ) == nullptr ||                                                 \
            ( JNIReferences::jni_class = reinterpret_cast<jclass>(env->NewGlobalRef(JNIReferences::jni_class)) ) == nullptr ) \
        {                                                                                                                     \
            goto fail;                                                                                                        \
        }                                                                                                                     \
    }

#define JNI_SET_METHOD(jni_class, jni_method, name, sig)                                                       \
    {                                                                                                          \
        JNI_LOG("method %s::%s: %s / %s", #jni_class, #jni_method, name, sig)                                  \
        if( ( JNIReferences::jni_method = env->GetMethodID(JNIReferences::jni_class, name, sig) ) == nullptr ) \
            goto fail;                                                                                         \
    }

#define JNI_SET_STATIC_METHOD(jni_class, jni_method, name, sig)                                                      \
    {                                                                                                                \
        JNI_LOG("static method %s::%s: %s / %s", #jni_class, #jni_method, name, sig)                                 \
        if( ( JNIReferences::jni_method = env->GetStaticMethodID(JNIReferences::jni_class, name, sig) ) == nullptr ) \
            goto fail;                                                                                               \
    }

#define JNI_SET_FIELD(jni_class, jni_field, name, sig)                                                       \
    {                                                                                                        \
        JNI_LOG("field %s::%s: %s / %s", #jni_class, #jni_field, name, sig)                                  \
        if( ( JNIReferences::jni_field = env->GetFieldID(JNIReferences::jni_class, name, sig) ) == nullptr ) \
            goto fail;                                                                                       \
    }

    JNI_SET_CLASS(classString, "java/lang/String")

    JNI_SET_CLASS(classDouble, "java/lang/Double")
    JNI_SET_METHOD(classDouble, methodDoubleConstructor, "<init>", "(D)V")

    JNI_SET_CLASS(classInteger, "java/lang/Integer")
    JNI_SET_METHOD(classInteger, methodIntegerConstructor, "<init>", "(I)V")

    JNI_SET_CLASS(classBoolean, "java/lang/Boolean")
    JNI_SET_METHOD(classBoolean, methodBooleanConstructor, "<init>", "(Z)V")
    JNI_SET_METHOD(classBoolean, methodBoolean_booleanValue, "booleanValue", "()Z")

    JNI_SET_CLASS(classArrayList, "java/util/ArrayList")
    JNI_SET_METHOD(classArrayList, methodArrayListConstructor, "<init>", "()V")
    JNI_SET_METHOD(classArrayList, methodListSize, "size", "()I")
    JNI_SET_METHOD(classArrayList, methodListGet, "get", "(I)Ljava/lang/Object;")
    JNI_SET_METHOD(classArrayList, methodListAdd, "add", "(Ljava/lang/Object;)Z")

    JNI_SET_CLASS(classIterator, "java/util/Iterator")
    JNI_SET_METHOD(classIterator, methodIteratorHasNext, "hasNext", "()Z")
    JNI_SET_METHOD(classIterator, methodIteratorNext, "next", "()Ljava/lang/Object;")

    JNI_SET_CLASS(classSet, "java/util/Set")
    JNI_SET_METHOD(classSet, methodSetIterator, "iterator", "()Ljava/util/Iterator;")

    JNI_SET_CLASS(classHashMap, "java/util/HashMap")
    JNI_SET_METHOD(classHashMap, methodHashMapConstructor, "<init>", "()V")
    JNI_SET_METHOD(classHashMap, methodHashMapPut, "put", "(Ljava/lang/Object;Ljava/lang/Object;)Ljava/lang/Object;")

    JNI_SET_CLASS(classBundle, "android/os/Bundle")
    JNI_SET_METHOD(classBundle, methodBundleConstructor, "<init>", "()V")
    JNI_SET_METHOD(classBundle, methodBundlePutString, "putString", "(Ljava/lang/String;Ljava/lang/String;)V")
    JNI_SET_METHOD(classBundle, methodBundlePutDouble, "putDouble", "(Ljava/lang/String;D)V")
    JNI_SET_METHOD(classBundle, methodBundlePutInt, "putInt", "(Ljava/lang/String;I)V")
    JNI_SET_METHOD(classBundle, methodBundlePutBoolean, "putBoolean", "(Ljava/lang/String;Z)V")
    JNI_SET_METHOD(classBundle, methodBundlePutIntArray, "putIntArray", "(Ljava/lang/String;[I)V")
    JNI_SET_METHOD(classBundle, methodBundlePutParcelableArray, "putParcelableArray", "(Ljava/lang/String;[Landroid/os/Parcelable;)V")
    JNI_SET_METHOD(classBundle, methodBundleGet, "get", "(Ljava/lang/String;)Ljava/lang/Object;")
    JNI_SET_METHOD(classBundle, methodBundleKeySet, "keySet","()Ljava/util/Set;")

    JNI_SET_CLASS(classLatLng, "com/google/android/gms/maps/model/LatLng")
    JNI_SET_METHOD(classLatLng, methodLatLngConstructor, "<init>", "(DD)V")
    JNI_SET_FIELD(classLatLng, fieldLatLngLatitude, "latitude", "D")
    JNI_SET_FIELD(classLatLng, fieldLatLngLongitude, "longitude", "D")

    JNI_SET_CLASS(classLatLngBounds, "com/google/android/gms/maps/model/LatLngBounds")
    JNI_SET_METHOD(classLatLngBounds, methodLatLngBoundsConstructor, "<init>", "(Lcom/google/android/gms/maps/model/LatLng;Lcom/google/android/gms/maps/model/LatLng;)V")

    JNI_SET_CLASS(classPffStartModeParameter, "gov/census/cspro/engine/PffStartModeParameter")
    JNI_SET_METHOD(classPffStartModeParameter, methodPffStartModeParameterConstructor, "<init>", "(ID)V")
    JNI_SET_FIELD(classPffStartModeParameter, fieldPffStartModeParameterAction, "action", "I")
    JNI_SET_FIELD(classPffStartModeParameter, fieldPffStartModeParameterModifyCasePosition, "modifyCasePosition", "D")

    JNI_SET_CLASS(classActionInvokerListener, "gov/census/cspro/engine/ActionInvokerListener")
    JNI_SET_METHOD(classActionInvokerListener, methodActionInvokerListener_onGetDisplayOptions, "onGetDisplayOptions", "(I)Ljava/lang/String;")
    JNI_SET_METHOD(classActionInvokerListener, methodActionInvokerListener_onSetDisplayOptions, "onSetDisplayOptions", "(Ljava/lang/String;I)Ljava/lang/Boolean;")
    JNI_SET_METHOD(classActionInvokerListener, methodActionInvokerListener_onSetWebViewOptions, "onSetWebViewOptions", "(Ljava/lang/String;)V")
    JNI_SET_METHOD(classActionInvokerListener, methodActionInvokerListener_onClose, "onClose", "(Ljava/lang/String;I)Ljava/lang/Boolean;")
    JNI_SET_METHOD(classActionInvokerListener, methodActionInvokerListener_onEngineProgramControlExecuted, "onEngineProgramControlExecuted", "()Z")
    JNI_SET_METHOD(classActionInvokerListener, methodActionInvokerListener_onPostWebMessage, "onPostWebMessage", "(Ljava/lang/String;Ljava/lang/String;)V")
    JNI_SET_METHOD(classActionInvokerListener, methodActionInvokerListener_onConsoleLog, "onConsoleLog", "(Ljava/lang/String;)V")

    JNI_SET_CLASS(classActionInvokerActivityResult, "gov/census/cspro/ActionInvokerActivityResult")
    JNI_SET_METHOD(classActionInvokerActivityResult, methodActionInvokerActivityResultConstructor, "<init>", "(Ljava/lang/String;Ljava/lang/String;)V")

    JNI_SET_CLASS(classVirtualFile, "gov/census/cspro/html/VirtualFile")
    JNI_SET_METHOD(classVirtualFile, methodVirtualFileConstructor, "<init>", "([BLjava/lang/String;)V")

    JNI_SET_CLASS(classBluetoothObexTransport, "gov/census/cspro/smartsync/p2p/BluetoothObexTransport")
    JNI_SET_METHOD(classBluetoothObexTransport, methodBluetoothObexTransportConstructor, "<init>", "(Landroid/bluetooth/BluetoothSocket;)V")
    JNI_SET_METHOD(classBluetoothObexTransport, methodBluetoothObexTransportRead, "read", "([BII)I")
    JNI_SET_METHOD(classBluetoothObexTransport, methodBluetoothObexTransportWrite, "write", "([B)V")
    JNI_SET_METHOD(classBluetoothObexTransport, methodBluetoothObexTransportClose, "close", "()V")

    JNI_SET_CLASS(classAndroidHttpConnection, "gov/census/cspro/smartsync/http/AndroidHttpConnection")
    JNI_SET_METHOD(classAndroidHttpConnection, methodAndroidHttpConnectionConstructor, "<init>", "()V")
    JNI_SET_METHOD(classAndroidHttpConnection, methodAndroidHttpConnectionRequest, "request", "(Ljava/lang/String;Ljava/lang/String;Lgov/census/cspro/smartsync/http/IStreamWrapper;I[Ljava/lang/String;)Lgov/census/cspro/smartsync/http/HttpResponse;")
    JNI_SET_METHOD(classAndroidHttpConnection, methodAndroidHttpConnectionSetListener, "setListener", "(Lgov/census/cspro/smartsync/SyncListenerWrapper;)V")

    JNI_SET_CLASS(classHttpResponse, "gov/census/cspro/smartsync/http/HttpResponse")
    JNI_SET_METHOD(classHttpResponse, methodHttpResponseGetHttpStatus, "getHttpStatus", "()I")
    JNI_SET_METHOD(classHttpResponse, methodHttpResponseGetBody, "getBody", "()Ljava/io/InputStream;")
    JNI_SET_METHOD(classHttpResponse, methodHttpResponseGetHeaders, "getHeaders", "()Ljava/util/List;")
    JNI_SET_METHOD(classHttpResponse, methodHttpResponseClose, "close", "()V")

    JNI_SET_CLASS(classInputStream, "java/io/InputStream")
    JNI_SET_METHOD(classInputStream, methodInputStreamRead, "read", "([B)I")
    JNI_SET_METHOD(classInputStream, methodInputStreamClose, "close", "()V")

    JNI_SET_CLASS(classOStreamWrapper, "gov/census/cspro/smartsync/http/OStreamWrapper")
    JNI_SET_METHOD(classOStreamWrapper, methodOStreamWrapperConstructor, "<init>", "(J)V")
    JNI_SET_FIELD(classOStreamWrapper, fieldOStreamWrapperNativeOStream, "nativeOStream", "J")

    JNI_SET_CLASS(classIStreamWrapper, "gov/census/cspro/smartsync/http/IStreamWrapper")
    JNI_SET_METHOD(classIStreamWrapper, methodIStreamWrapperConstructor, "<init>", "(J)V")
    JNI_SET_FIELD(classIStreamWrapper, fieldIStreamWrapperNativeIStream, "nativeIStream", "J")

    JNI_SET_CLASS(classSyncListenerWrapper, "gov/census/cspro/smartsync/SyncListenerWrapper")
    JNI_SET_METHOD(classSyncListenerWrapper, methodSyncListenerWrapperConstructor, "<init>", "(J)V")
    JNI_SET_FIELD(classSyncListenerWrapper, fieldSyncListenerWrapperNativeListener, "nativeListener", "J")

    JNI_SET_CLASS(classAndroidFtpConnection, "gov/census/cspro/smartsync/ftp/AndroidFtpConnection")
    JNI_SET_METHOD(classAndroidFtpConnection, methodAndroidFtpConnectionConstructor, "<init>", "()V")
    JNI_SET_METHOD(classAndroidFtpConnection, methodAndroidFtpConnectionConnect, "connect", "(Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;)V")
    JNI_SET_METHOD(classAndroidFtpConnection, methodAndroidFtpConnectionDisconnect, "disconnect", "()V")
    JNI_SET_METHOD(classAndroidFtpConnection, methodAndroidFtpConnectionDownload, "download", "(Ljava/lang/String;Ljava/lang/String;)V")
    JNI_SET_METHOD(classAndroidFtpConnection, methodAndroidFtpConnectionUpload, "upload", "(Ljava/lang/String;Ljava/lang/String;)V")
    JNI_SET_METHOD(classAndroidFtpConnection, methodAndroidFtpConnectionUploadStream, "upload", "(Ljava/io/InputStream;JLjava/lang/String;)V")
    JNI_SET_METHOD(classAndroidFtpConnection, methodAndroidFtpConnectionGetDirectoryListing, "getDirectoryListing", "(Ljava/lang/String;)[Lgov/census/cspro/util/FileInfo;")
    JNI_SET_METHOD(classAndroidFtpConnection, methodAndroidFtpConnectionSetListener, "setListener", "(Lgov/census/cspro/smartsync/SyncListenerWrapper;)V")
    JNI_SET_METHOD(classAndroidFtpConnection, methodAndroidFtpConnectionGetLastModifiedTime, "getLastModifiedTime", "(Ljava/lang/String;)J")

    JNI_SET_CLASS(classFileInfo, "gov/census/cspro/util/FileInfo")
    JNI_SET_METHOD(classFileInfo, methodFileInfoGetName, "getName", "()Ljava/lang/String;")
    JNI_SET_METHOD(classFileInfo, methodFileInfoGetIsDirectory, "getIsDirectory", "()Z")
    JNI_SET_METHOD(classFileInfo, methodFileInfoGetSize, "getSize", "()J")
    JNI_SET_METHOD(classFileInfo, methodFileInfoGetLastModifiedTimeSeconds, "getLastModifiedTimeSeconds", "()J")

    JNI_SET_CLASS(classApplicationInterface, "gov/census/cspro/engine/ApplicationInterface")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceRefreshNotes, "refreshNotes", "()V")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceDisplayCSHtmlDlg, "displayCSHtmlDlg", "(Ljava/lang/String;Ljava/lang/String;)Ljava/lang/String;")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceDisplayHtmlDialogFunctionDlg, "displayHtmlDialogFunctionDlg", "(Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;)J")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceShowModalDialog, "showModalDialog", "(Ljava/lang/String;Ljava/lang/String;I)I")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceExecsystem, "exexecsystem", "(Ljava/lang/String;Z)J")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceChoiceDialog, "choiceDialog", "(Ljava/lang/String;[Ljava/lang/String;)J")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceErrmsg, "exerrmsg", "(Ljava/lang/String;Ljava/lang/String;[Ljava/lang/String;)J")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceEditnote, "exeditnote", "(Ljava/lang/String;Ljava/lang/String;Z)Ljava/lang/String;")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceGpsOpen, "gpsOpen", "()Z")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceGpsClose, "gpsClose", "()Z")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceGpsRead, "gpsRead", "(IILjava/lang/String;)Ljava/lang/String;")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceGpsReadLast, "gpsReadLast", "()Ljava/lang/String;")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceGpsReadInteractive, "gpsReadInteractive", "(ZLgov/census/cspro/engine/BaseMapSelection;Ljava/lang/String;D)Ljava/lang/String;")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceUserbar, "exuserbar", "(Z[Ljava/lang/String;)V")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceShow, "exshow", "([Ljava/lang/String;[I[Ljava/lang/String;Ljava/lang/String;)J")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceSelect, "exselcase", "([Ljava/lang/String;[Ljava/lang/String;Ljava/lang/String;Z)Ljava/lang/String;")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceExecPFF, "execPff", "(Ljava/lang/String;)Z")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceGetDeviceID, "exgetdeviceid", "()Ljava/lang/String;")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceGetMaxDisplaySize, "getMaxDisplaySize", "(Z)I")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceGetMediaFilePaths, "getMediaFilePaths", "(I)Ljava/lang/Object;")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceIsNetworkConnected, "isNetworkConnected", "(ZZ)Z")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfacePrompt, "exprompt", "(Ljava/lang/String;Ljava/lang/String;ZZZZ)Ljava/lang/String;")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceGetProperty, "getProperty", "(Ljava/lang/String;)Ljava/lang/String;")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceSetProperty, "setProperty", "(Ljava/lang/String;Ljava/lang/String;)V")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceShowProgressDialog, "showProgressDialog", "(Ljava/lang/String;)V")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceHideProgressDialog, "hideProgressDialog", "()V")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceUpdateProgressDialog, "updateProgressDialog", "(ILjava/lang/String;)V")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceChooseBluetoothDevice, "chooseBluetoothDevice", "()Ljava/lang/String;")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceAuthorizeDropbox, "authorizeDropbox", "()Ljava/lang/String;")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceAuthorizeGoogleDrive, "authorizeGoogleDrive", "(Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;Ljava/util/Map;)Ljava/lang/String;")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceLoginDialog, "loginDialog", "(Ljava/lang/String;Z)Ljava/lang/String;")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceStoreCredential, "storeCredential", "(Ljava/lang/String;Ljava/lang/String;)V")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceRetrieveCredential, "retrieveCredential", "(Ljava/lang/String;)Ljava/lang/String;")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceParadataDriverManager, "paradataDriverManager", "(II)Ljava/lang/Object;")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceParadataDeviceQuery, "paradataDeviceQuery", "(I[Ljava/lang/String;)V")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceGetLocaleLanguage, "getLocaleLanguage", "()Ljava/lang/String;")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceViewFile, "viewFile", "(Ljava/lang/String;)V")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceViewWebPageWithJavaScriptInterface, "viewWebPageWithJavaScriptInterface", "(Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;)J")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceMediaScanFiles, "mediaScanFiles", "([Ljava/lang/String;)V")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceCreateSharableUri, "createSharableUri", "(Ljava/lang/String;Z)Ljava/lang/String;")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceFileCopySharableUri, "fileCopySharableUri", "(Ljava/lang/String;Ljava/lang/String;)V")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceGetPassword, "getPassword", "(Ljava/lang/String;Ljava/lang/String;Z)Ljava/lang/String;")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceBarcodeRead, "barcodeRead", "(Ljava/lang/String;)Ljava/lang/String;")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceRunSystemApp, "runSystemApp", "(Ljava/lang/String;Ljava/lang/String;Landroid/os/Bundle;)Landroid/os/Bundle;")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceAudioPlay, "audioPlay", "(Ljava/lang/String;Ljava/lang/String;)Z")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceAudioStartRecording, "audioStartRecording", "(Ljava/lang/String;DI)Z")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceAudioStopRecording, "audioStopRecording", "()Z")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceAudioRecordInteractive, "audioRecordInteractive", "(Ljava/lang/String;Ljava/lang/String;I)Z")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceImageTakePhoto, "takePhoto", "(Ljava/lang/String;)Ljava/lang/String;")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceImageCaptureSignature, "captureSignature", "(Ljava/lang/String;)Ljava/lang/String;")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceLaunchHtmlMap, "launchHtmlMap", "(JLjava/lang/String;)V")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceGeometryTracePolygon, "tracePolygon", "(Lgov/census/cspro/maps/geojson/Polygon;Lgov/census/cspro/maps/MapUI;)Ljava/util/List;")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceGeometryWalkPolygon, "walkPolygon", "(Lgov/census/cspro/maps/geojson/Polygon;Lgov/census/cspro/maps/MapUI;)Ljava/util/List;")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceClipboardGetText, "clipboardGetText", "()Ljava/lang/String;")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceClipboardPutText, "clipboardPutText", "(Ljava/lang/String;)V")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceCreatePinShortcut, "createPinShortcut", "(Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;)V")
    JNI_SET_STATIC_METHOD(classApplicationInterface, methodApplicationInterfaceShowSelectDocumentDialog, "showSelectDocumentDialog", "([Ljava/lang/String;Z)[Ljava/lang/String;")

    JNI_SET_CLASS(classValuePair, "gov/census/cspro/dict/ValuePair")
    JNI_SET_METHOD(classValuePair, classValuePairConstructor, "<init>", "(Ljava/lang/String;Ljava/lang/String;ILjava/lang/String;Z)V")

    JNI_SET_CLASS(classCaseTreeNode, "gov/census/cspro/form/CaseTreeNode")
    JNI_SET_METHOD(classCaseTreeNode, methodCaseTreeNodeConstructor, "<init>", "(ILjava/lang/String;Ljava/lang/String;Ljava/lang/String;III[IZ)V")
    JNI_SET_METHOD(classCaseTreeNode, methodCaseTreeNodeAddChild, "addChild", "(Lgov/census/cspro/form/CaseTreeNode;)V")

    JNI_SET_CLASS(classCaseTreeUpdate, "gov/census/cspro/form/CaseTreeUpdate")
    JNI_SET_METHOD(classCaseTreeUpdate, methodCaseTreeUpdateConstructor, "<init>", "(ILgov/census/cspro/form/CaseTreeNode;II)V")

    JNI_SET_CLASS(classUuid, "java/util/UUID")
    JNI_SET_METHOD(classUuid, methodUuidConstructor, "<init>", "(JJ)V")

    JNI_SET_CLASS(classFieldNote, "gov/census/cspro/form/FieldNote")
    JNI_SET_METHOD(classFieldNote, classFieldNoteConstructor, "<init>", "(JLjava/lang/String;Ljava/lang/String;ZILjava/lang/String;Ljava/lang/String;)V")

    JNI_SET_CLASS(classAndroidBluetoothAdapter, "gov/census/cspro/smartsync/p2p/AndroidBluetoothAdapter")
    JNI_SET_STATIC_METHOD(classAndroidBluetoothAdapter, methodAndroidBluetoothAdapterCreate, "create", "()Lgov/census/cspro/smartsync/p2p/AndroidBluetoothAdapter;")
    JNI_SET_METHOD(classAndroidBluetoothAdapter, methodAndroidBluetoothAdapterConnectToRemoteDevice, "connectToRemoteDevice", "(Ljava/lang/String;Ljava/lang/String;Ljava/util/UUID;)Landroid/bluetooth/BluetoothSocket;")
    JNI_SET_METHOD(classAndroidBluetoothAdapter, methodAndroidBluetoothAdapterAcceptConnection, "acceptConnection", "(Ljava/util/UUID;)Landroid/bluetooth/BluetoothSocket;")
    JNI_SET_METHOD(classAndroidBluetoothAdapter, methodAndroidBluetoothAdapterEnable, "enable", "()V")
    JNI_SET_METHOD(classAndroidBluetoothAdapter, methodAndroidBluetoothAdapterDisable, "disable", "()V")
    JNI_SET_METHOD(classAndroidBluetoothAdapter, methodAndroidBluetoothAdapterIsEnabled, "isEnabled", "()Z")
    JNI_SET_METHOD(classAndroidBluetoothAdapter, methodAndroidBluetoothAdapterGetName, "getName", "()Ljava/lang/String;")
    JNI_SET_METHOD(classAndroidBluetoothAdapter, methodAndroidBluetoothAdapterSetName, "setName", "(Ljava/lang/String;)Ljava/lang/String;")

    JNI_SET_CLASS(classCaseSummary, "gov/census/cspro/data/CaseSummary")
    JNI_SET_METHOD(classCaseSummary, methodCaseSummaryConstructor, "<init>", "(Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;DZDD)V")

    JNI_SET_CLASS(classDeploymentPackage, "gov/census/cspro/smartsync/addapp/DeploymentPackage")
    JNI_SET_METHOD(classDeploymentPackage, methodDeploymentPackageConstructor, "<init>", "(Ljava/lang/String;Ljava/lang/String;Ljava/util/Date;Ljava/util/Date;Ljava/lang/String;I)V")
    JNI_SET_METHOD(classDeploymentPackage, methodDeploymentPackageGetName, "getName", "()Ljava/lang/String;")
    JNI_SET_METHOD(classDeploymentPackage, methodDeploymentPackageGetDescription, "getDescription", "()Ljava/lang/String;")
    JNI_SET_METHOD(classDeploymentPackage, methodDeploymentPackageGetBuildTime, "getBuildTime", "()Ljava/util/Date;")

    JNI_SET_CLASS(classDate, "java/util/Date")
    JNI_SET_METHOD(classDate, methodDateConstructorLong, "<init>", "(J)V")
    JNI_SET_METHOD(classDate, methodDateGetTime, "getTime", "()J")

    JNI_SET_CLASS(classCDEField, "gov/census/cspro/form/CDEField")
    JNI_SET_METHOD(classCDEField, methodCDEFieldConstructor, "<init>", "(JLjava/lang/String;Ljava/lang/String;ILjava/lang/String;Ljava/lang/String;Ljava/lang/String;ZZIIILjava/lang/String;ZZZIDDD[Lgov/census/cspro/dict/ValuePair;Ljava/lang/Double;Ljava/lang/String;Ljava/lang/Integer;[I)V")

    JNI_SET_CLASS(classAndroidMapUI, "gov/census/cspro/maps/MapUI")
    JNI_SET_METHOD(classAndroidMapUI, methodAndroidMapUIConstructor, "<init>", "()V")
    JNI_SET_METHOD(classAndroidMapUI, methodAndroidMapUIShow, "show", "()I")
    JNI_SET_METHOD(classAndroidMapUI, methodAndroidMapUIHide, "hide", "()I")
    JNI_SET_METHOD(classAndroidMapUI, methodAndroidMapUISaveSnapshot, "saveSnapshot", "(Ljava/lang/String;)Ljava/lang/String;")
    JNI_SET_METHOD(classAndroidMapUI, methodAndroidMapUIWaitForEvent, "waitForEvent", "()Lgov/census/cspro/maps/MapEvent;")
    JNI_SET_METHOD(classAndroidMapUI, methodAndroidMapUIAddMarker, "addMarker", "(DD)I")
    JNI_SET_METHOD(classAndroidMapUI, methodAndroidMapUIRemoveMarker, "removeMarker", "(I)I")
    JNI_SET_METHOD(classAndroidMapUI, methodAndroidMapUIClearMarkers, "clearMarkers", "()V")
    JNI_SET_METHOD(classAndroidMapUI, methodAndroidMapUISetMarkerImage, "setMarkerImage", "(ILjava/lang/String;)I")
    JNI_SET_METHOD(classAndroidMapUI, methodAndroidMapUISetMarkerText, "setMarkerText", "(ILjava/lang/String;II)I")
    JNI_SET_METHOD(classAndroidMapUI, methodAndroidMapUISetMarkerOnClick, "setMarkerOnClick", "(II)I")
    JNI_SET_METHOD(classAndroidMapUI, methodAndroidMapUISetMarkerOnClickInfoWindow, "setMarkerOnClickInfoWindow", "(II)I")
    JNI_SET_METHOD(classAndroidMapUI, methodAndroidMapUISetMarkerOnDrag, "setMarkerOnDrag", "(II)I")
    JNI_SET_METHOD(classAndroidMapUI, methodAndroidMapUISetMarkerDescription, "setMarkerDescription", "(ILjava/lang/String;)I")
    JNI_SET_METHOD(classAndroidMapUI, methodAndroidMapUISetMarkerLocation, "setMarkerLocation", "(IDD)I")
    JNI_SET_METHOD(classAndroidMapUI, methodAndroidMapUIGetMarkerLocation, "getMarkerLocation", "(I[D)I")
    JNI_SET_METHOD(classAndroidMapUI, methodAndroidMapUIAddImageButton, "addImageButton", "(Ljava/lang/String;I)I")
    JNI_SET_METHOD(classAndroidMapUI, methodAndroidMapUIAddTextButton, "addTextButton", "(Ljava/lang/String;I)I")
    JNI_SET_METHOD(classAndroidMapUI, methodAndroidMapUIRemoveButton, "removeButton", "(I)I")
    JNI_SET_METHOD(classAndroidMapUI, methodAndroidMapUIClearButtons, "clearButtons", "()V")
    JNI_SET_METHOD(classAndroidMapUI, methodAndroidMapUIClear, "clear", "()V")
    JNI_SET_METHOD(classAndroidMapUI, methodAndroidMapUISetBaseMap, "setBaseMap", "(Lgov/census/cspro/engine/BaseMapSelection;)I")
    JNI_SET_METHOD(classAndroidMapUI, methodAndroidMapUISetShowCompass, "setShowCompass", "(Z)V")
    JNI_SET_METHOD(classAndroidMapUI, methodAndroidMapUISetShowCurrentLocation, "setShowCurrentLocation", "(Z)I")
    JNI_SET_METHOD(classAndroidMapUI, methodAndroidMapUISetTitle, "setTitle", "(Ljava/lang/String;)I")
    JNI_SET_METHOD(classAndroidMapUI, methodAndroidMapUIZoomToPoint, "zoomToPoint", "(DDF)I")
    JNI_SET_METHOD(classAndroidMapUI, methodAndroidMapUIZoomToBounds, "zoomToBounds", "(DDDDD)I")
    JNI_SET_METHOD(classAndroidMapUI, methodAndroidMapUISetCamera, "setCamera", "(Lgov/census/cspro/maps/MapCameraPosition;)I")
    JNI_SET_METHOD(classAndroidMapUI, methodAndroidMapUIAddGeometry, "addGeometry", "(Lgov/census/cspro/maps/geojson/FeatureCollection;)I")
    JNI_SET_METHOD(classAndroidMapUI, methodAndroidMapUIRemoveGeometry, "removeGeometry", "(I)I")
    JNI_SET_METHOD(classAndroidMapUI, methodAndroidMapUIClearGeometry, "clearGeometry", "()V")

    JNI_SET_CLASS(classMapEvent, "gov/census/cspro/maps/MapEvent")
    JNI_SET_FIELD(classMapEvent, fieldMapEventEventCode, "eventCode", "I")
    JNI_SET_METHOD(classMapEvent, methodMapEventGetMarkerId, "getMarkerId", "()I")
    JNI_SET_FIELD(classMapEvent, fieldMapEventCallbackId, "callbackId", "I")
    JNI_SET_FIELD(classMapEvent, fieldMapEventLatitude, "latitude", "D")
    JNI_SET_FIELD(classMapEvent, fieldMapEventLongitude, "longitude", "D")
    JNI_SET_FIELD(classMapEvent, fieldMapEventCameraPosition, "camera", "Lgov/census/cspro/maps/MapCameraPosition;")

    JNI_SET_CLASS(classMapCameraPosition, "gov/census/cspro/maps/MapCameraPosition")
    JNI_SET_METHOD(classMapCameraPosition, methodMapCameraPositionConstructor, "<init>", "(DDFF)V")
    JNI_SET_FIELD(classMapCameraPosition, fieldMapCameraPositionLatitude, "latitude", "D")
    JNI_SET_FIELD(classMapCameraPosition, fieldMapCameraPositionLongitude, "longitude", "D")
    JNI_SET_FIELD(classMapCameraPosition, fieldMapCameraPositionZoom, "zoom", "F")
    JNI_SET_FIELD(classMapCameraPosition, fieldMapCameraPositionBearing, "bearing", "F")

    JNI_SET_CLASS(classHtmlMapActivity, "gov/census/cspro/maps/HtmlMapActivity")
    JNI_SET_METHOD(classHtmlMapActivity, methodHtmlMapActivityHandleRequest, "handleRequest", "(ILjava/lang/String;)Z")

    JNI_SET_CLASS(classAppMappingOptions, "gov/census/cspro/engine/AppMappingOptions")
    JNI_SET_METHOD(classAppMappingOptions, methodAppMappingOptionsConstructor, "<init>", "(Ljava/lang/String;Ljava/lang/String;)V")

    JNI_SET_CLASS(classBaseMapSelection, "gov/census/cspro/engine/BaseMapSelection")
    JNI_SET_METHOD(classBaseMapSelection, methodBaseMapSelectionConstructor, "<init>", "(ILjava/lang/String;)V")

    JNI_SET_CLASS(classGeoJsonFeatureCollection, "gov/census/cspro/maps/geojson/FeatureCollection")
    JNI_SET_METHOD(classGeoJsonFeatureCollection, methodGeoJsonFeatureCollectionConstructor, "<init>", "(Ljava/util/List;Lcom/google/android/gms/maps/model/LatLngBounds;)V")

    JNI_SET_CLASS(classGeoJsonFeature, "gov/census/cspro/maps/geojson/Feature")
    JNI_SET_METHOD(classGeoJsonFeature, methodGeoJsonFeatureConstructor, "<init>", "(Lgov/census/cspro/maps/geojson/Geometry;Ljava/util/Map;)V")

    JNI_SET_CLASS(classGeoJsonPoint, "gov/census/cspro/maps/geojson/Point")
    JNI_SET_METHOD(classGeoJsonPoint, methodGeoJsonPointConstructor, "<init>", "(Lcom/google/android/gms/maps/model/LatLng;)V")

    JNI_SET_CLASS(classGeoJsonMultiPoint, "gov/census/cspro/maps/geojson/MultiPoint")
    JNI_SET_METHOD(classGeoJsonMultiPoint, methodGeoJsonMultiPointConstructor, "<init>", "(Ljava/util/List;)V")

    JNI_SET_CLASS(classGeoJsonLineString, "gov/census/cspro/maps/geojson/LineString")
    JNI_SET_METHOD(classGeoJsonLineString, methodGeoJsonLineStringConstructor, "<init>", "(Ljava/util/List;)V")

    JNI_SET_CLASS(classGeoJsonMultiLineString, "gov/census/cspro/maps/geojson/MultiLineString")
    JNI_SET_METHOD(classGeoJsonMultiLineString, methodGeoJsonMultiLineStringConstructor, "<init>", "(Ljava/util/List;)V")

    JNI_SET_CLASS(classGeoJsonPolygon, "gov/census/cspro/maps/geojson/Polygon")
    JNI_SET_METHOD(classGeoJsonPolygon, methodGeoJsonPolygonConstructor, "<init>", "(Ljava/util/List;)V")

    JNI_SET_CLASS(classGeoJsonMultiPolygon, "gov/census/cspro/maps/geojson/MultiPolygon")
    JNI_SET_METHOD(classGeoJsonMultiPolygon, methodGeoJsonMultiPolygonConstructor, "<init>", "(Ljava/util/List;)V")

    JNI_SET_CLASS(classGeoJsonGeometryCollection, "gov/census/cspro/maps/geojson/GeometryCollection")
    JNI_SET_METHOD(classGeoJsonGeometryCollection, methodGeoJsonGeometryCollectionConstructor, "<init>", "(Ljava/util/List;)V")

    // LOOK AT 'IMPORTANT NOTE' ABOVE WHEN ADDING REFERENCES

    return JNI_VERSION_1_6;

fail:
    ASSERT(false);
    return -1;
}
