# Suppress missing SLF4J binding warnings.
-dontwarn org.slf4j.impl.StaticLoggerBinder

# Prevent R8/ProGuard from renaming or stripping JNI native method signatures.
-keepclassmembers class * {
    native <methods>;
}

# Keep classes and members accessed via JNI (in JNIHelpers.cpp).
# This will prevent these names from being obfuscated.
-keep class com.google.android.gms.maps.model.LatLng { *; }
-keep class com.google.android.gms.maps.model.LatLngBounds { *; }
-keep class gov.census.cspro.ActionInvokerActivityResult { *; }
-keep class gov.census.cspro.data.CaseSummary { *; }
-keep class gov.census.cspro.dict.ValuePair { *; }
-keep class gov.census.cspro.engine.ActionInvokerListener { *; }
-keep class gov.census.cspro.engine.ApplicationInterface { *; }
-keep class gov.census.cspro.engine.AppMappingOptions { *; }
-keep class gov.census.cspro.engine.BaseMapSelection { *; }
-keep class gov.census.cspro.engine.PffStartModeParameter { *; }
-keep class gov.census.cspro.form.CaseTreeNode { *; }
-keep class gov.census.cspro.form.CaseTreeUpdate { *; }
-keep class gov.census.cspro.form.CDEField { *; }
-keep class gov.census.cspro.form.FieldNote { *; }
-keep class gov.census.cspro.html.VirtualFile { *; }
-keep class gov.census.cspro.maps.geojson.Feature { *; }
-keep class gov.census.cspro.maps.geojson.FeatureCollection { *; }
-keep class gov.census.cspro.maps.geojson.Geometry { *; }
-keep class gov.census.cspro.maps.geojson.GeometryCollection { *; }
-keep class gov.census.cspro.maps.geojson.LineString { *; }
-keep class gov.census.cspro.maps.geojson.MultiLineString { *; }
-keep class gov.census.cspro.maps.geojson.MultiPoint { *; }
-keep class gov.census.cspro.maps.geojson.MultiPolygon { *; }
-keep class gov.census.cspro.maps.geojson.Point { *; }
-keep class gov.census.cspro.maps.geojson.Polygon { *; }
-keep class gov.census.cspro.maps.HtmlMapActivity { *; }
-keep class gov.census.cspro.maps.MapCameraPosition { *; }
-keep class gov.census.cspro.maps.MapEvent { *; }
-keep class gov.census.cspro.maps.MapUI { *; }
-keep class gov.census.cspro.smartsync.addapp.DeploymentPackage { *; }
-keep class gov.census.cspro.smartsync.ftp.AndroidFtpConnection { *; }
-keep class gov.census.cspro.smartsync.http.AndroidHttpConnection { *; }
-keep class gov.census.cspro.smartsync.http.HttpResponse { *; }
-keep class gov.census.cspro.smartsync.http.IStreamWrapper { *; }
-keep class gov.census.cspro.smartsync.http.OStreamWrapper { *; }
-keep class gov.census.cspro.smartsync.p2p.AndroidBluetoothAdapter { *; }
-keep class gov.census.cspro.smartsync.p2p.BluetoothObexTransport { *; }
-keep class gov.census.cspro.smartsync.SyncListenerWrapper { *; }
-keep class gov.census.cspro.util.FileInfo { *; }
