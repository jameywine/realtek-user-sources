<%@LANGUAGE="VBSCRIPT" CODEPAGE="65001"%>
<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<!--系统默认模板-->
<HTML>
<HEAD>
<TITLE>中国移动-WLAN配置</TITLE>
<META http-equiv=pragma content=no-cache>
<META http-equiv=cache-control content="no-cache, must-revalidate">
<META http-equiv=content-type content="text/html; charset=utf-8">
<META http-equiv=content-script-type content=text/javascript>
<!--系统公共css-->
<STYLE type=text/css>
@import url(/style/default.css);
</STYLE>
<!--系统公共脚本-->
<SCRIPT language="javascript" src="common.js"></SCRIPT>
<script type="text/javascript" src="share.js"></script>
<SCRIPT language="javascript" type="text/javascript">

var min_beacon_interval = <% checkWrite("min_beacon_interval"); %>;
var cgi_wlCurrentChannel = "11"; // 当前信道
//var cgi_wlBssid = "wlBssid"; // wlBssid值
var enbl = true; // 取wlEnbl值；true 表示启用无线, false 则不启用。
var ssid = "CMCC-one"; // SSID值
var txPower = "100"; // 发送功率
//var hiddenSSID = true; // 取消广播的开关, false 表示启用广播，true 表示不启用广播
var wlanMode = 1; // WLAN模式
var wlBandMode = 0;
var easymesh_role = <% checkWrite("easymesh_role"); %>;
var ssid2_enable = "<% checkWrite("ssid2_enable"); %>";
var ssid2_only_enable = "<% checkWrite("ssid2_only_enable"); %>";
var ssidprefix_enable = "<% checkWrite("ssidprefix_enable"); %>";
var defaultBand = <% checkWrite("band"); %>;
var wlan_band_steering_prefer_idx = <% checkWrite("PREFER_BAND_IDX"); %>;
var wlan_band_steering_enable = <% checkWrite("WLAN_BAND_STEERING_ENABLE"); %>;
var wlan_index = <% checkWrite("wlan_idx"); %>;
var ssid_idx_now = 0;  //SSID1
var _Band2G5GSupport = new Array();
var regDomain; //, defaultChan;
var _wlanEnabled = new Array();
var _band = new Array();
var _ssid = new Array();
var _bssid = new Array();
var _chan = new Array();
var _chanwid = new Array();
var _ctlband = new Array();
var _txRate = new Array();
var _txpower = new Array();
var _txpower_high = new Array();
var _hiddenSSID = new Array();
var _wlCurrentChannel = new Array();
var _auto = new Array();
var _rf_used = new Array();
var _shortGI0 = new Array();
var _defaultKeyidx = new Array();  
var wlan_num = <% checkWrite("wlan_num"); %>;
var wlan_support_8812e = <% checkWrite("wlan_support_8812e"); %>;
var wlan_support_11ax = <% checkWrite("wlan_support_11ax"); %>;
var wlan_wifi5_wifi6_comp = <% checkWrite("wlan_wifi5_wifi6_comp"); %>;
var wlan_support_160M = <% checkWrite("wlan_support_160M"); %>;
var dfs_enable=<% checkWrite("dfs_enable"); %>;
var wlan_sta_control = 0;
var wlan_module_enable = <% checkWrite("wlan_module_enable"); %>;
var wlan_rate_prior_enable = <% checkWrite("wlan_rate_prior_enable"); %>;
var wlan_txpower_high_enable = <% checkWrite("wlan_txpower_high_enable"); %>;
var wlan_show_andlink_txpower = <% checkWrite("wlan_show_andlink_txpower"); %>;
var wlan_use_vap_as_ssid1 = <% checkWrite("wlan_use_vap_as_ssid1"); %>;
var _wlan_rate_prior = new Array();
var _wlan_11k = new Array();
var _wlan_11v = new Array();
var _wlan_beacon_interval = new Array();
var _wlan_dtim_period = new Array();
var _wep_key1 = new Array();
var _wep_key2 = new Array();
var _wep_key3 = new Array();
var _wep_key4 = new Array();
var _ssidpri = new Array();
var channel_list_5g_dfs =[[],
					  [36,40,44,48,52,56,60,64,100,104,108,112,116,120,124,128,132,136,140,144,149,153,157,161,165],
					  [36,40,44,48,52,56,60,64,100,104,108,112,116,132,136,140,144,149,153,157,161,165],
					  [36,40,44,48,52,56,60,64,100,104,108,112,116,120,124,128,132,136,140],
					  [36,40,44,48,52,56,60,64,100,104,108,112,116,120,124,128,132,136,140],
					  [36,40,44,48,52,56,60,64,100,104,108,112,116,120,124,128,132,136,140],
					  [36,40,44,48,52,56,60,64,100,104,108,112,116,120,124,128,132,136,140],
					  [36,40,44,48,52,56,60,64,100,104,108,112,116,120,124,128,132,136,140],
					  [34,38,42,46],
					  [36,40,44,48],
					  [36,40,44,48,52,56,60,64],
					  [56,60,64,100,104,108,112,116,136,140,149,153,157,161,165],
					  [36,40,44,48,52,56,60,64,132,136,140,149,153,157,161,165],
					  [36,40,44,48,52,56,60,64,149,153,157,161,165],
    			      [36,40,44,48,52,56,60,64,100,104,108,112,116,136,140,149,153,157,161,165],
    			      [36,40,44,48,52,56,60,64,100,104,108,112,116,136,140,149,153,157,161,165],
    			      [36,40,44,48,52,56,60,64,100,104,108,112,116,120,124,128,132,136,140,144,149,153,157,161,165,169,173,177]
					  ];


var channel_list_5g =[[],
					  [36,40,44,48,149,153,157,161,165],
					  [36,40,44,48,149,153,157,161,165],
					  [36,40,44,48],
					  [36,40,44,48],
					  [36,40,44,48],
					  [36,40,44,48],
					  [36,40,44,48],
					  [34,38,42,46],
					  [36,40,44,48],
					  [36,40,44,48],
					  [56,60,64,149,153,157,161,165],
					  [36,40,44,48,149,153,157,161,165],
					  [36,40,44,48,149,153,157,161,165],
    			      [36,40,44,48,149,153,157,161,165],
    			      [36,40,44,48,149,153,157,161,165],
    			      [36,40,44,48,149,153,157,161,165,169,173,177]
					  ];
var user_mode = <% checkWrite("user_mode"); %>;

/*Auth*/
//var ssidIdx = <% checkWrite("wlan_idx"); %>;//SSID索引号
var wpa="tkip+aes";//用于判断后表列回显
var mode = "open";//网络认证方式
var bcntpsubcriber = "1";//网络认证方式开关：0表示不可编辑，1表示可编辑
var wlssidlist="China_kkk";//列表显示
var wep = "enabled";//sep加密分别为：enabled，disabled
var wlCorerev = "3";//WPA加密:大于等于3时,WPA 加密列表值分别为："TKIP", "AES", "TKIP+AES"；否则WPA 加密列表值"TKIP"
var bit = "0";//密钥长度:WEP128=0;WEP64=1
var wpapskValue = "00005544";//WPA预共享密钥
var wepkValue = "11111";//WEP预共享密钥
var wpapskUpInter = "55";//WPA更新会话密钥间隔
var keyIdx = "1";//网络密钥索引号分别对应：1,2,3,4
var keys = new Array( "key1", "key2","key3", "key4" ); //网络密钥值列表

var defPskLen, defPskFormat;
var wps20;
var wpa3_disable_wps = 0;
var oldMethod;
var wlanMode;
var encrypt_value;
var cipher_value;
var wpa2cipher_value;
var _wlan_mode=new Array();
var _encrypt=new Array();
var _enable1X=new Array();
var _wpaAuth=new Array();
var _wpaPSKFormat=new Array();
var _wpaPSK=new Array();
var _rsPort=new Array();
var _rsIpAddr=new Array();
var _rsPassword=new Array();
var _uCipher=new Array();
var _wpa2uCipher=new Array();
var _wepAuth=new Array();
var _wepLen=new Array();
var _wepKeyFormat=new Array();
var _wlan_isNmode=new Array();
var _wapi_auth=new Array();
var _wapi_auth_pskForm=new Array();
var _wapi_auth_pskVal=new Array();
var wlan_band_config_mbssid = 0;
<% checkWrite("wlan_band_config_mbssid"); %>

/*WPS*/
var _WPS_running = new Array(); //running 
var wscDisable=new Array();
var ssidpri_support = <% checkWrite("ssidpri_support"); %>;

<% init_wlan_page(); %>
// <% checkWrite("wl_txRate"); %>
<% checkWrite("wl_chno"); %>
/********************************************************************
**          on document load
********************************************************************/
/*Auth*/

function is_11ax_5g(band)
{
	if((_Band2G5GSupport[0]==2) && (band & 128))
		return 1;
	else
		return 0;
}

function get_by_id(id)
{
	with( document) {
		return getElementById(id);
	}
}

function getSelectVal(id)
{
	with(document) {
		return get_by_id(id).value;
	}
}

function show_wpa_settings()
{
	get_by_id("show_wpa_psk2").style.display = "";		
}

function wapiauthtypechange()
{
    var wapiauth = get_by_id("wapiAuth");
    if(wapiauth.value == 2){
        get_by_id("show_wapi_psk1").style.display = "";
        get_by_id("show_wapi_psk2").style.display = "";
        get_by_id("show_wapi_cert").style.display = "none";
    }
    else{
        get_by_id("show_wapi_psk1").style.display = "none";
        get_by_id("show_wapi_psk2").style.display = "none";
        get_by_id("show_wapi_cert").style.display = "";
    }
}
function show_authentication()
{	
	var security = get_by_id("security_method");
	var form1 = document.wlanSetup;

	if (wlanMode==1 && security.value == 6) {	/* client and WIFI_SEC_WPA2_MIXED */
		alert("Not allowed for the Client mode.");
		security.value = oldMethod;
		return false;
	}
	oldMethod = security.value;
	get_by_id("show_wep_auth").style.display = "none";
	get_by_id("setting_wep").style.display = "none";
	get_by_id("setting_wpa").style.display = "none";
	get_by_id("show_wpa_cipher").style.display = "none";
	get_by_id("show_wpa2_cipher").style.display = "none";
	get_by_id("show_wpa3_cipher").style.display = "none";
	
	get_by_id("setting_wapi").style.display ="none";
	get_by_id("show_wapi_cipher").style.display = "none";
	get_by_id("show_wapi_psk1").style.display = "none";
	get_by_id("show_wapi_psk2").style.display = "none";
    get_by_id("show_wapi_cert").style.display = "none";

	if (security.value == 1) {	/* WIFI_SEC_WEP */
		get_by_id("show_wep_auth").style.display = "";
		if (wlanMode == 1)
			get_by_id("setting_wep").style.display = "";
		else {
			get_by_id("setting_wep").style.display = "";
		}
	}else if (security.value == 2 || security.value == 4 || security.value == 6){	/* WIFI_SEC_WPA/WIFI_SEC_WPA2/WIFI_SEC_WPA2_MIXED */
		get_by_id("setting_wpa").style.display = "";
		if (security.value == 2) {	/* WIFI_SEC_WPA */
			get_by_id("show_wpa_cipher").style.display = "";
			/*if(encrypt_value != security.value){
				form1.ciphersuite.value = 1;
			}
			else{*/
				if(cipher_value == 1)
					form1.ciphersuite.value = 1;
				if(cipher_value == 2)
					form1.ciphersuite.value = 2;
				if(cipher_value == 3)
					form1.ciphersuite.value = 3;
			//}
		}
		if(security.value == 4) {	/* WIFI_SEC_WPA2 */
			get_by_id("show_wpa2_cipher").style.display = "";
			/*if(encrypt_value != security.value){
				form1.wpa2ciphersuite.value = 2;
			}
			else{*/
				if(wpa2cipher_value == 1)
					form1.wpa2ciphersuite.value = 1;
				if(wpa2cipher_value == 2)
					form1.wpa2ciphersuite.value = 2;
				if(wpa2cipher_value == 3)
					form1.wpa2ciphersuite.value = 3;
			//}
		}
		if(security.value == 6){	/* WIFI_SEC_WPA2_MIXED */
			get_by_id("show_wpa_cipher").style.display = "";
			get_by_id("show_wpa2_cipher").style.display = "";
			/*if(encrypt_value != security.value){
				form1.ciphersuite.value = 1;
				form1.wpa2ciphersuite.value = 2;
			}
			else{*/
				if(cipher_value == 1)
					form1.ciphersuite.value = 1;
				if(cipher_value == 2)
					form1.ciphersuite.value = 2;
				if(cipher_value == 3)
					form1.ciphersuite.value = 3;
				if(wpa2cipher_value == 1)
					form1.wpa2ciphersuite.value = 1;
				if(wpa2cipher_value == 2)
					form1.wpa2ciphersuite.value = 2;
				if(wpa2cipher_value == 3)
					form1.wpa2ciphersuite.value = 3;
			//}
		}
		show_wpa_settings();
	}else if(security.value == 8){	/* WAPI-PSK */
			get_by_id("setting_wapi").style.display ="";
            get_by_id("show_wapi_cipher").style.display = "";
		    wapiauthtypechange();	
    }
	else if(security.value == 16 || security.value == 20)  /*WIFI_SEC_WPA3/WIFI_SEC_WPA2_WPA3_MIXED*/ 
	{
		get_by_id("setting_wpa").style.display = "";
		get_by_id("show_wpa3_cipher").style.display = "";
		get_by_id("wpa3ciphersuite").disabled = true;
		form1.wpa3ciphersuite.value = 2; //show aes
		show_wpa_settings();
	}

	hidePassWord();
	wps_settings_check();
}

function setDefaultKeyValue(form, wlan_id)
{
	if (form.elements["length"+wlan_id].selectedIndex == 0) {
		if (form.elements["format"+wlan_id].selectedIndex == 0) {
			form.elements["key"].maxLength = 5;
			form.elements["key_1"].maxLength = 5;
			form.elements["key_2"].maxLength = 5;
			form.elements["key_3"].maxLength = 5;
		}
		else {
			form.elements["key"].maxLength = 10;
			form.elements["key_1"].maxLength = 10;
			form.elements["key_2"].maxLength = 10;
			form.elements["key_3"].maxLength = 10;
		}
	}
	else {
		if (form.elements["format"+wlan_id].selectedIndex == 0) {
			form.elements["key"].maxLength = 13;		
			form.elements["key_1"].maxLength = 13;	
			form.elements["key_2"].maxLength = 13;	
			form.elements["key_3"].maxLength = 13;	
		}
		else {
			form.elements["key"].maxLength = 26;
			form.elements["key_1"].maxLength = 26;
			form.elements["key_2"].maxLength = 26;
			form.elements["key_3"].maxLength = 26;
		}
	}
}

function updateWepFormat(form, wlan_id)
{
	if (form.elements["length" + wlan_id].selectedIndex == 0) {
		form.elements["format" + wlan_id].options[0].text = 'ASCII (5 characters)';
		form.elements["format" + wlan_id].options[1].text = 'Hex (10 characters)';
	}
	else {
		form.elements["format" + wlan_id].options[0].text = 'ASCII (13 characters)';
		form.elements["format" + wlan_id].options[1].text = 'Hex (26 characters)';
	}
	setDefaultKeyValue(form, wlan_id);
}

function checkWEPString(str)
{
	if (/[^a-fA-F0-9]/.test(str))
		return 0;
	else
		return 1;
}

function check_wepkey()
{
	form = document.wlanSetup;
	var keyLen;
	if (form.length0.selectedIndex == 0) {
  		if (form.format0.selectedIndex == 0)
			keyLen = 5;
		else
			keyLen = 10;
	}
	else {
		if (form.format0.selectedIndex == 0)
			keyLen = 13;
		else
			keyLen = 26;
	}
	if((form.defaultKeyidx.selectedIndex==0) || (form.key0.value.length !=0))
	{
		if (form.key0.value.length != keyLen) {
			alert('不合法的key length值, 应为' + keyLen + '字元');
			form.key0.focus();
			return 0;
		}
	}

	if((form.defaultKeyidx.selectedIndex==1) || (form.key1.value.length !=0))
	{
		if (form.key1.value.length != keyLen) {
			alert('不合法的key length值, 应为' + keyLen + '字元');
			form.key1.focus();
			return 0;
		}
	}

	if((form.defaultKeyidx.selectedIndex==2) || (form.key2.value.length !=0))
	{
		if (form.key2.value.length != keyLen) {
			alert('不合法的key length值, 应为' + keyLen + '字元');
			form.key2.focus();
			return 0;
		}
	}

	if((form.defaultKeyidx.selectedIndex==3) || (form.key3.value.length !=0))
	{
		if (form.key3.value.length != keyLen) {
			alert('不合法的key length值, 应为' + keyLen + '字元');
			form.key3.focus();
			return 0;
		}
	}

	if(document.wlanSetup.defaultKeyidx.selectedIndex==0)
	if (form.key0.value == "*****" ||
		form.key0.value == "**********" ||
		form.key0.value == "*************" ||
		form.key0.value == "**************************" )
		return 1;

	/* if (form.format0.selectedIndex==0) */{
		if (form.key0.value.length == 0){
			get_by_id("key").style.display = "none";
			get_by_id("empty_key").style.display = "";
			form.key0.value=0;
		}
		if (form.key1.value.length == 0){
			get_by_id("key_1").style.display = "none";
			get_by_id("empty_key_1").style.display = "";
			form.key1.value=0;
		}
		if (form.key2.value.length == 0){
			get_by_id("key_2").style.display = "none";
			get_by_id("empty_key_2").style.display = "";
			form.key2.value=0;
		}
		if (form.key3.value.length == 0){
			get_by_id("key_3").style.display = "none";
			get_by_id("empty_key_3").style.display = "";
			form.key3.value=0;
		}
		return 1;
	}
	//if(document.wlanSetup.defaultKeyidx.selectedIndex==0)
	if (((form.defaultKeyidx.selectedIndex==0) || (form.key0.value.length != 0))
		&& (checkWEPString(form.key0.value) == 0))
	{
		alert("不合法的key值, 应为十六进制 (0-9 or a-f).");
		form.key0.focus();
		return 0;
	}
	if (((form.defaultKeyidx.selectedIndex==1) || (form.key1.value.length != 0))
		&& (checkWEPString(form.key1.value) == 0))
	{
		alert("不合法的key值, 应为十六进制 (0-9 or a-f).");
		form.key1.focus();
		return 0;
	}
	if (((form.defaultKeyidx.selectedIndex==2) || (form.key2.value.length != 0))
		&& (checkWEPString(form.key2.value) == 0))
	{
		alert("不合法的key值, 应为十六进制 (0-9 or a-f).");
		form.key2.focus();
		return 0;
	}
	if (((form.defaultKeyidx.selectedIndex==3) || (form.key3.value.length != 0))
		&& (checkWEPString(form.key3.value) == 0))
	{
		alert("不合法的key值, 应为十六进制 (0-9 or a-f).");
		form.key3.focus();
		return 0;
	}
	
	return 1;
}

function postSecurity(encrypt, enable1X, wpaAuth, wpaPSKFormat, wpaPSK, rsPort, rsIpAddr, rsPassword, uCipher, wpa2uCipher, wepAuth, wepLen, wepKeyFormat,wapi_auth,wapi_auth_pskForm,wapi_auth_pskVal) 
{	
	document.wlanSetup.security_method.value = encrypt;
	encrypt_value = encrypt;
	cipher_value = uCipher;
	wpa2cipher_value = wpa2uCipher;

//	if (encrypt == 2 || encrypt == 3)	/* ENCRYPT_WPA_TKIP or ENCRYPT_WPA_AES */
//		document.wlanSetup.security_method.value = 2;	/* WIFI_SEC_WPA */
//	else if (encrypt == 4 || encrypt == 5)	/* ENCRYPT_WPA2_TKIP or ENCRYPT_WPA2_AES */
//		document.wlanSetup.security_method.value = 3;	/* WIFI_SEC_WPA2 */
//	else if (encrypt == 6)	/* ENCRYPT_WPA2_MIXED */
//		document.wlanSetup.security_method.value = 4;	/* WIFI_SEC_WPA2_MIXED */
//	else if (encrypt == 7)	/* ENCRYPT_WAPI */
//		document.wlanSetup.security_method.value = 5;	/* WIFI_SEC_WAPI */
//	else	/* ENCRYPT_DISABLED or ENCRYPT_WEP */
//		document.wlanSetup.security_method.value = encrypt;	/* WIFI_SEC_NONE or WIFI_SEC_WEP */

	document.wlanSetup.pskFormat.value = wpaPSKFormat;
	document.wlanSetup.pskValue.value = wpaPSK;				

	if ( uCipher == 1 )
		document.wlanSetup.ciphersuite.value = 1;
	if ( uCipher == 2 )
		document.wlanSetup.ciphersuite.value = 2;
	if ( uCipher == 3 ) {
		document.wlanSetup.ciphersuite.value = 3;
	}

	if ( wpa2uCipher == 1 )
		document.wlanSetup.wpa2ciphersuite.value = 1;
	if ( wpa2uCipher == 2 )
		document.wlanSetup.wpa2ciphersuite.value = 2;
	if ( wpa2uCipher == 3 ) {
		document.wlanSetup.wpa2ciphersuite.value = 3;
	}	

	//document.wlanSetup.auth_type[wepAuth].checked = true;
	document.wlanSetup.auth_type.selectedIndex = wepAuth;
	
	if ( wepLen == 0 )
		document.wlanSetup.length0.value = 1;
	else
		document.wlanSetup.length0.value = wepLen;
	
	document.wlanSetup.format0.value = wepKeyFormat+1;			
	show_authentication();

	document.wlanSetup.wapiAuth.value = wapi_auth;
    wapiauthtypechange(); 
	document.wlanSetup.wapipskFormat.value = wapi_auth_pskForm;
	document.wlanSetup.wapipskValue.value = wapi_auth_pskVal;

	defPskLen = document.wlanSetup.pskValue.value.length;
	updateWepFormat(document.wlanSetup, 0);
}

function SSIDSelected(index)
{
	wlanMode = _wlan_mode[index];
	document.wlanSetup.isNmode.value = _wlan_isNmode[index];
	postSecurity(_encrypt[index], _enable1X[index],
		_wpaAuth[index], _wpaPSKFormat[index], unescapeHTML(_wpaPSK[index]),
		_rsPort[index], _rsIpAddr[index], _rsPassword[index],
		_uCipher[index], _wpa2uCipher[index], _wepAuth[index],
		_wepLen[index], _wepKeyFormat[index], _wapi_auth[index],_wapi_auth_pskForm[index],_wapi_auth_pskVal[index]);

	update_wep_key(document.wlanSetup, unescapeHTML(_wep_key1[index]), unescapeHTML(_wep_key2[index]), unescapeHTML(_wep_key3[index]), unescapeHTML(_wep_key4[index]));
	get_rate(_txRate[index]);

/*
	document.wlanSetup.wpaSSID.length = 0;

	if(ssidIdx==0)
	{
		document.wlanSetup.wpaSSID.options[0] = new Option("SSID1", "0", false, false);
		
		if(user_mode &&(ssid2_enable==1||ssid2_only_enable==1))
		{
			document.wlanSetup.wpaSSID.options[1] = new Option("SSID2", "1", false, false);
			document.wlanSetup.wpaSSID.length = 2;
		}
		else
			document.wlanSetup.wpaSSID.length = 1;

	}
	else
	{
		document.wlanSetup.wpaSSID.options[0] = new Option("SSID5", "0", false, false);
		document.wlanSetup.wpaSSID.length = 1;
	}
*/
}

/*End of Auth*/

function isIncludeInvalidCharNew(str)
{
	var unsafe = 0;
	var idx;
	
	for (idx = 0; idx < str.length; idx++) {
		unsafe = str.charCodeAt(idx)<=47 || ((str.charCodeAt(idx)>=58)&&(str.charCodeAt(idx)<=64))
		||((str.charCodeAt(idx)>=91)&&(str.charCodeAt(idx)<=96))||str.charCodeAt(idx)>=123;

		if(str.charCodeAt(idx)>19967 && str.charCodeAt(idx)<40870 || str[idx]=='-' || str[idx]=='_') 
			unsafe = 0;
			
		if(unsafe == true)
			return true;
	}
	return false;
}

function on_init()
{
	with (document.wlanSetup) {

		wlanEnabled.checked = wlan_module_enable;
		txpower.selectedIndex = _txpower[ssid_idx_now];
		hiddenSSID.checked = _hiddenSSID[ssid_idx_now];
		//elements.wlan_idx.value = 0;
		chanwid.selectedIndex = _chanwid[ssid_idx_now];
		shortGI0.selectedIndex = _shortGI0[ssid_idx_now];
		if(ssidpri_support==1)
			ssidpri.selectedIndex = _ssidpri[ssid_idx_now]; 
		wlSecCbClick(wlanEnabled);
	}

	with (document.wlanSetup) {
		defaultKeyidx.selectedIndex = _defaultKeyidx[ssid_idx_now];
		disableWPS.checked = !wscDisable[ssid_idx_now];
	}
		
	if(document.wlanSetup.elements["disableWPS"].checked)
	{
		get_by_id("show_wps_button").style.display = "";
		get_by_id("show_wps_pin").style.display = "";
		get_by_id("disableWPS").value = "ON";
	}
	else
	{
		get_by_id("show_wps_button").style.display = "none";
		get_by_id("show_wps_pin").style.display = "none";
		get_by_id("disableWPS").value = "OFF";
	}
	
	if(_WPS_running[ssid_idx_now] == 1)
	{
		get_by_id("triggerPBC").value = "Stop WPS";
	}
	else
	{
		get_by_id("triggerPBC").value = "Start WPS";
	}
	
	if(ssidprefix_enable == 1)
	{
		get_by_id("ssid_name").style.display = "";
	}
	else
	{
		//get_by_id("ssid_name").style.display= "none";
		get_by_id("ssid_namep").style.width = "44%";
	}
	
	//get_by_id("control-band-id-1").style.display = "none";
	//get_by_id("control-band-id-2").style.display = "";
	//get_by_id("control-band-id-1").style.display = "";
	//get_by_id("control-band-id-2").style.display = "none";

	wps_settings_check();
}

function wldisabled_ssid_encrypt(str){
	var val = str ? true : false;
	document.wlanSetup.ssid.disabled = val;
	document.wlanSetup.security_method.disabled = val;
	document.wlanSetup.auth_type.disabled = val;
	document.wlanSetup.length0.disabled = val;
	document.wlanSetup.format0.disabled = val;
	document.wlanSetup.key0.disabled = val;
	document.wlanSetup.pskValue.disabled = val;
	document.wlanSetup.ciphersuite.disabled = val;
	document.wlanSetup.wpa2ciphersuite.disabled = val;
	document.wlanSetup.wpa3ciphersuite.disabled = val;
}
/********************************************************************
**          on document update
********************************************************************/
function wlSecCbClick(cb) 
{
	var status = cb.checked;
	with (document.wlanSetup) {
		wlSecAll.style.display = status ? "block" : "none";
	}
	if(status)
		document.wlanSetup.pskValue.value = unescapeHTML(_wpaPSK[document.wlanSetup.wlSsidIdx.selectedIndex]);
}

function validateNum(str)
{
  for (var i=0; i<str.length; i++) {
        if ( !(str.charAt(i) >='0' && str.charAt(i) <= '9')) {
                alert("无效的值。它应该在十进制数字 (0-9)");
                return false;
        }
  }
  return true;
}

function calstrNum(str)
{ 
	var realNum = 0;
	chinese = 0;   
	
	for(i=0; i<str.length; i++) 
	{   
		if ((str.charCodeAt(i) & 0xff00) != 0)
			realNum+=2;     
		realNum++;   
	}
	
	return realNum;
}

/********************************************************************
**          on document submit
********************************************************************/
function on_submit(obj) 
{
	var str, band, basicRate = 0, operRate = 0, num, PrefixNum = 0;

	if(ssidprefix_enable==1)
		PrefixNum = 5;

	if (document.wlanSetup.wlanEnabled.checked) {
		str = document.wlanSetup.ssid.value;

		if (str.length == 0) {
			alert("SSID不能为空.");
			return;
		}

		if (calstrNum(str) > 32 - PrefixNum) {
			alert('SSID "' + str + '" 字符总和不能大于32个字符。');
			return;
		}

		/*if (isIncludeInvalidCharNew(str)) {
			alert("SSID 含有非法字符，请重新输入!");
			return;
		}*/

		if ( validateNum(document.wlanSetup.beaconInterval.value) == 0 ) {
			document.wlanSetup.beaconInterval.focus();
			return;
		}

		num = parseInt(document.wlanSetup.beaconInterval.value);
		if (document.wlanSetup.beaconInterval.value=="" || num < min_beacon_interval || num > 1024) {
			alert("Beacon信标帧发送间隔应介于"+min_beacon_interval+"~1024之间");
			document.wlanSetup.beaconInterval.focus();
			return;
		}

		if ( validateNum(document.wlanSetup.dtimPeriod.value) == 0 ) {
			document.wlanSetup.dtimPeriod.focus();
			return;
		}

		num = parseInt(document.wlanSetup.dtimPeriod.value);
		if (document.wlanSetup.dtimPeriod.value=="" || num < 1 || num > 255) {
			alert("DTIM间隔隔应介于1~255之间");
			document.wlanSetup.dtimPeriod.focus();
			return;
		}


		band = parseInt(document.wlanSetup.band.value, 10) + 1;

		/* band:
		   bit 0 == 802.11b, bit 1 == 802.11g,
		   bit 2 == 802.11a, bit 3 == 802.11n
		*/

		/* basicRate, operRate:
		   bit 0 == 1M
		   bit 1 == 2M
		   bit 2 == 5M
		   bit 3 == 11M
		   bit 4 == 6M
		   bit 5 == 9M
		   bit 6 == 12M
		   bit 7 == 18M
		   bit 8 == 24M
		   bit 9 == 36M
		   bit 10 == 48M
		   bit 11 == 54M
		*/ 

		/* 802.11b */
		if (band & 1) {
			operRate |= 0xf;
			basicRate |= 0xf;
		}
		/* 802.11g */
		if (band & 2) {
			operRate|=0xff0;
			if (!(band & 1)) {
				basicRate=0xf;
			}
		}
		/* 802.11a */
		if(band & 4){
			operRate|=0xff0;
			basicRate=0x1f0;
		}

		/* 802.11n */
		if (band & 8) {
			if (!(band & 3))
				operRate|=0xff0;
			if ((band & 1) || (band & 2))
				basicRate=0xf;
			else if(band & 4)
				basicRate = 0x1f0;
			else if(_Band2G5GSupport[0] == 1)
				basicRate=0xf;
			else
				basicRate=0x1f0;
		}

		/* 802.11ac, 802.11ax */
		if((band & 64)||(band & 128)) {
			if(_Band2G5GSupport[0] == 1)
				basicRate = 0xf;
			else
				basicRate = 0x1f0;

			operRate|=0xff0;
		}

		operRate |= basicRate;
		document.wlanSetup.basicrates.value = basicRate;
		document.wlanSetup.operrates.value = operRate;
		if(document.wlanSetup.wlSsidIdx.selectedIndex == 0  && document.wlanSetup.hiddenSSID.checked)
			alert("通知: 当隐藏SSID时, WPS会被关闭!");
	}
		
	form = document.wlanSetup;
	if (form.security_method.value == 0) {	/* WIFI_SEC_NONE */
		alert("警告: 未设定加密! 网路可能不安全!"); //Warning : security is not set!this may be dangerous!
	}

	if (form.security_method.value == 1) {	/* WIFI_SEC_WEP */
		if (check_wepkey() == false)
			return false;	
		if(document.wlanSetup.wlSsidIdx.selectedIndex == 0 && document.wlanSetup.wlanEnabled.checked)
			alert("通知: 当使用WEP时, WPS会被关闭!"); //Info : WPS will be disabled when using WEP!
	}
	else if (form.security_method.value == 2 || form.security_method.value == 4 || form.security_method.value == 6) {	/* WPA or WPA2 or WPA2 mixed */
		if (form.security_method.value == 2) {	/* WIFI_SEC_WPA */
		
			/*if (form.ciphersuite.value == 3) 
			{
				alert("不能同时选择TKIP and AES"); //Can't select TKIP and AES in the same time.
				return false;
			}*/
			//document.wlanSetup.disableWPS.checked = false;
			
			if(document.wlanSetup.wlSsidIdx.selectedIndex == 0 && document.wlanSetup.wlanEnabled.checked)
				alert("通知: 当使用WPA only时, WPS会被关闭!"); //Info : WPS will be disabled when using WPA only!
		}

    if (form.security_method.value == 4) {	/* WIFI_SEC_WPA2 */

			/*if (form.wpa2ciphersuite.value == 3) 
			{
				alert("不能同时选择TKIP and AES"); //Can't select TKIP and AES in the same time.
				return false;
			}*/
			if (form.wpa2ciphersuite.value == 1) 
			{
				if (wps20)
				{
					//document.wlanSetup.disableWPS.checked = false;
					
					if(document.wlanSetup.wlSsidIdx.selectedIndex == 0 && document.wlanSetup.wlanEnabled.checked)
						alert("通知: 当使用TKIP only时, WPS会被关闭!"); //Info : WPS will be disabled when using TKIP only!
				}
			}
    }
	if (form.security_method.value == 6) {	/* WIFI_SEC_WPA2_MIXED */
	
			/*if (wlanMode == 1 && ((form.ciphersuite.value == 3) || (form.wpa2ciphersuite.value == 3))) 
			{
				alert("在client模式, 不能同时选择TKIP and AES"); //In the Client mode, you can't select TKIP and AES in the same time.
				return false;				
			}*/

			if (wps20 && form.ciphersuite.value == 1 && form.wpa2ciphersuite.value == 1)			
			{
					if(document.wlanSetup.wlSsidIdx.selectedIndex == 0 && document.wlanSetup.wlanEnabled.checked)
						alert("通知: 当使用TKIP only时, WPS会被关闭!"); //Info : WPS will be disabled when using TKIP only!
						
					//document.wlanSetup.disableWPS.checked = false;
			}
		}

		var str = form.pskValue.value;
		if (form.security_method.value > 1) {
			if(str.length == 64){	
				for (var i=0; i<str.length; i++) {
					if ( (str.charAt(i) >= '0' && str.charAt(i) <= '9') ||
							(str.charAt(i) >= 'a' && str.charAt(i) <= 'f') ||
							(str.charAt(i) >= 'A' && str.charAt(i) <= 'F') )
							continue;
					alert("预共享密钥的值无效。它应该是在十六进制数字 (0-9 或 a 至 f)。");
					form.pskValue.focus();
					return false;
				}
				form.pskFormat.value = 1;
			}
			else
			{
				if(document.wlanSetup.wlanEnabled.checked)
				{
					if (str.length < 8) {
						alert('預共享密钥至少8个字元'); //Pre-Shared Key value should be set at least 8 characters.
						form.pskValue.focus();
						return false;
					}
					if (str.length > 63) {
						alert('預共享密钥应少于64个字元'); //Pre-Shared Key value should be less than 64 characters.
						form.pskValue.focus();
						return false;
					}
					if (checkPrintableString(form.pskValue.value) == 0) {
						alert('无效的預共享密钥'); //Invalid Pre-Shared Key !
						form.pskValue.focus();
						return false;
					}
					form.pskFormat.value = 0;
				}
			}
		}
	}
	else if(form.security_method.value == 16 || form.security_method.value == 20)
	{
		var str = form.pskValue.value;
		if (form.security_method.value > 1) {
			if(str.length == 64 && (form.security_method.value & 16) == 0){
				for (var i=0; i<str.length; i++) {
					if ( (str.charAt(i) >= '0' && str.charAt(i) <= '9') ||
							(str.charAt(i) >= 'a' && str.charAt(i) <= 'f') ||
							(str.charAt(i) >= 'A' && str.charAt(i) <= 'F') )
							continue;
					alert("预共享密钥的值无效。它应该是在十六进制数字 (0-9 或 a 至 f)。");
					form.pskValue.focus();
					return false;
				}
				form.pskFormat.value = 1;
			}
			else{
				
				if (str.length < 8) {
					alert('預共享密钥至少8个字元'); //Pre-Shared Key value should be set at least 8 characters.
					form.pskValue.focus();
					return false;
				}
				if (str.length > 63) {
					alert('預共享密钥应少于64个字元'); //Pre-Shared Key value should be less than 64 characters.
					form.pskValue.focus();
					return false;
				}
				if (checkPrintableString(form.pskValue.value) == 0) {
					alert('无效的預共享密钥'); //Invalid Pre-Shared Key !
					form.pskValue.focus();
					return false;
				}
				form.pskFormat.value = 0;
			}
		}

		if(wpa3_disable_wps && form.security_method.value == 16)
			alert("通知: 当使用WPA3 only时, WPS会被关闭!");
	}
	if(ssid_idx_now == 0 && document.wlanSetup.disableWPS.checked == true){ //check only for root ssid
		if(saveChangesWPS(document.wlanSetup) == false)
			return false;
	}

	if(wlan_band_steering_prefer_idx == 0 || wlan_band_steering_prefer_idx == 1){
		if(wlan_band_steering_prefer_idx != wlan_index)
			wldisabled_ssid_encrypt(0);
	}

	obj.isclick = 1;
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
	document.wlanSetup.submit();
}

function get_rate(curRate)
{
	var rate_mask = new Array(255,1,1,1,1,2,2,2,2,2,2,2,2,4,4,4,4,4,4,4,4,8,8,8,8,8,8,8,8,16,16,16,16,16,16,16,16,32,32,32,32,32,32,32,32);
	var rate_name = new Array("Auto","1M","2M","5.5M","11M","6M","9M","12M","18M","24M","36M","48M","54M", "MCS0", "MCS1",
		"MCS2", "MCS3", "MCS4", "MCS5", "MCS6", "MCS7", "MCS8", "MCS9", "MCS10", "MCS11", "MCS12", "MCS13", "MCS14", "MCS15",
		"MCS16", "MCS17", "MCS18", "MCS19", "MCS20", "MCS21", "MCS22", "MCS23",
		"MCS24", "MCS25", "MCS26", "MCS27", "MCS28", "MCS29", "MCS30", "MCS31");
	var vht_rate_name=["NSS1-MCS0","NSS1-MCS1","NSS1-MCS2","NSS1-MCS3","NSS1-MCS4",
		"NSS1-MCS5","NSS1-MCS6","NSS1-MCS7","NSS1-MCS8","NSS1-MCS9",
		"NSS2-MCS0","NSS2-MCS1","NSS2-MCS2","NSS2-MCS3","NSS2-MCS4",
		"NSS2-MCS5","NSS2-MCS6","NSS2-MCS7","NSS2-MCS8","NSS2-MCS9",
		"NSS3-MCS0","NSS3-MCS1","NSS3-MCS2","NSS3-MCS3","NSS3-MCS4",
		"NSS3-MCS5","NSS3-MCS6","NSS3-MCS7","NSS3-MCS8","NSS3-MCS9",
		"NSS4-MCS0","NSS4-MCS1","NSS4-MCS2","NSS4-MCS3","NSS4-MCS4",
		"NSS4-MCS5","NSS4-MCS6","NSS4-MCS7","NSS4-MCS8","NSS4-MCS9"];

	var he_rate_name=["HE-NSS1-MCS0","HE-NSS1-MCS1","HE-NSS1-MCS2","HE-NSS1-MCS3","HE-NSS1-MCS4",
		"HE-NSS1-MCS5","HE-NSS1-MCS6","HE-NSS1-MCS7","HE-NSS1-MCS8","HE-NSS1-MCS9","HE-NSS1-MCS10","HE-NSS1-MCS11",
		"HE-NSS2-MCS0","HE-NSS2-MCS1","HE-NSS2-MCS2","HE-NSS2-MCS3","HE-NSS2-MCS4",
		"HE-NSS2-MCS5","HE-NSS2-MCS6","HE-NSS2-MCS7","HE-NSS2-MCS8","HE-NSS2-MCS9","HE-NSS2-MCS10","HE-NSS2-MCS11",
		"HE-NSS4-MCS0","HE-NSS4-MCS1","HE-NSS4-MCS2","HE-NSS4-MCS3","HE-NSS4-MCS4",
		"HE-NSS4-MCS5","HE-NSS4-MCS6","HE-NSS4-MCS7","HE-NSS4-MCS8","HE-NSS4-MCS9","HE-NSS4-MCS10","HE-NSS4-MCS11",
		"HE-NSS8-MCS0","HE-NSS8-MCS1","HE-NSS8-MCS2","HE-NSS8-MCS3","HE-NSS8-MCS4",
		"HE-NSS8-MCS5","HE-NSS8-MCS6","HE-NSS8-MCS7","HE-NSS8-MCS8","HE-NSS8-MCS9","HE-NSS8-MCS10","HE-NSS8-MCS11"];

	var rate, mask,idx=0, i;
	var band = parseInt(document.wlanSetup.band.value, 10) + 1;
	//var wlan_idx = document.wlanSetup.elements["wlan_idx"].value;
	var rf_num = _rf_used[ssid_idx_now];
	var auto = _auto[ssid_idx_now];
	
	// band:
	//   bit 0 == 802.11b, bit 1 == 802.11g,
	//  bit 2 == 802.11a, bit 3 == 802.11n
	//

	mask = 0;
	if (auto)
		curRate = 0;
	if (band & 1)
		mask |= 1;
	if ((band & 2) || (band & 4))
		mask |= 2;
	if (band & 8) {
		if (rf_num == 4)
			mask |= 60;
		else if (rf_num == 3)
			mask |= 28;
		else if (rf_num == 2)
			mask |= 12;	
		else
			mask |= 4;
	}
	if (band & 64)
		mask |= 64;
	if (band & 128)
		mask |= 128;

	document.wlanSetup.txRate.length = 0;
	//document.wlanSetup.txRateUp.length = 0;
	
	var rateNameLength = rate_name.length;
	if(getSelectVal('security_method') == 1)
		rateNameLength -= 16;
	
	for (i = 0; i < rateNameLength; i++) {
		if (rate_mask[i] & mask) {
			if(wlan_support_11ax == 1 && wlan_wifi5_wifi6_comp == 0){
				if(i == 0)
					rate = 0;
				else if(i < 13)
					rate = i-1;
				else
					rate = (0x80 + i-13);
			}
			else{
				if (i>=29)
					rate = ((1<<28)+(i-29));
				else
					rate = (i == 0) ? 0 : 1 << (i - 1);
			}
			//document.wlanSetup.txRateUp.options[idx] = new Option(rate_name[i], i, false, curRate == rate);
			document.wlanSetup.txRate.options[idx++] = new Option(rate_name[i], i, false, curRate == rate);
		}
	}
	if(band & 64){
		vht_num = rf_num*10;
		for (i=0; i<vht_num; i++) {
			if(wlan_support_11ax == 1 && wlan_wifi5_wifi6_comp == 0){
				rate = 0x100 + Math.floor(i/10)*(0x10)+(i%10);
			}
			else{
				rate = (((1 << 31)>>>0) + i);
			}
			//document.wlanSetup.txRateUp.options[idx] = new Option(vht_rate_name[i], (i+30), false, curRate == rate);
			document.wlanSetup.txRate.options[idx++] = new Option(vht_rate_name[i], (i+45), false, curRate == rate);
		}
	}
	if(band & 128){
		he_num = rf_num*12;
		for (i=0; i<he_num; i++) {
			if(wlan_support_11ax == 1 && wlan_wifi5_wifi6_comp == 0){
				rate = 0x180 + Math.floor(i/12)*(0x10)+(i%12);
			}
			else{
				rate = (((1 << 31)>>>0) + 40 + i);
			}
			document.wlanSetup.txRate.options[idx++] = new Option(he_rate_name[i], (i+85), false, curRate == rate);
		}
	}

	if(_auto[ssid_idx_now]) 
	{
		document.wlanSetup.txRate.selectedIndex = 0;
		//document.wlanSetup.txRateUp.selectedIndex = 0;
	}
}

function showhidetr(element, show)
{
	var status;

	status = show ? "" : "none";

	if (document.getElementById) {
		// standard
		document.getElementById(element).style.display = status;
	} else if (document.all) {
		// old IE
		document.all[element].style.display = status;
	} else if (document.layers) {
		// Netscape 4
		document.layers[element].display = status;
	}
}

function updatePage(byHand)
{
	var band = parseInt(document.wlanSetup.band.value, 10) + 1;

	showhidetr("optionfor11n", (band >= 8) && document.wlanSetup.wlanEnabled.checked);
	showhidetr("ShortGI", (band >= 8) && document.wlanSetup.wlanEnabled.checked);
	//if(_Band2G5GSupport[0]==2) //5G
	//	showhidetr("SpeedID", (band != 4) && document.wlanSetup.wlanEnabled.checked);	
	//else
	//	showhidetr("SpeedID", ((band == 8)||(band == 11)) && document.wlanSetup.wlanEnabled.checked);
	//showhidetr("SpeedIDup", (band <= 3) && document.wlanSetup.wlanEnabled.checked);
		
	updateChannel(byHand);
}

function updateChannel(byHand)
{
	var idx_value= document.wlanSetup.band.selectedIndex;
	var band_value= parseInt(document.wlanSetup.band.value, 10) + 1; 

	/* Tsai: change channel by hand ? */
	if (byHand) {
		wlan_channel = parseInt(document.wlanSetup.chan.value, 10);
	} else {
		wlan_channel = _chan[ssid_idx_now];
	}

	showcontrolsideband_updated(band_value, idx_value);
	showchannelbound_updated(band_value, byHand);

	updateChannelBound();

	/* Tsai: update wlan_channel because chan may be changed */
	wlan_channel = parseInt(document.wlanSetup.chan.value, 10);

	if (document.wlanSetup.chanwid.selectedIndex == 0 || wlan_channel == 0)
		document.wlanSetup.ctlband.disabled = true;
	else
		document.wlanSetup.ctlband.disabled = false;

	if(document.wlanSetup.chan.disabled == true)
		document.wlanSetup.ctlband.disabled = true;

	if(easymesh_role == 2)
		document.wlanSetup.chan.disabled = true;
}

function updateChannel2()
{
	var idx_value= document.wlanSetup.band.selectedIndex;
	var band_value= parseInt(document.wlanSetup.band.value, 10) + 1; 

	wlan_channel = parseInt(document.wlanSetup.chan.value, 10);

	showcontrolsideband_updated(band_value, idx_value);

	updateChannelBound();

	/* Tsai: update wlan_channel because chan may be changed */
	wlan_channel = parseInt(document.wlanSetup.chan.value, 10);

	if (document.wlanSetup.chanwid.selectedIndex == 0 || wlan_channel == 0)
		document.wlanSetup.ctlband.disabled = true;
	else
		document.wlanSetup.ctlband.disabled = false;

	if(document.wlanSetup.chan.disabled == true)
		document.wlanSetup.ctlband.disabled = true;
}

function updateChan_selectedIndex()
{
	var chan_number_idx=document.wlanSetup.chan.selectedIndex;
	var chan_number= document.wlanSetup.chan.options[chan_number_idx].value;
	var band_value= parseInt(document.wlanSetup.band.value, 10) + 1;

	wlan_channel = chan_number;
	if(chan_number == 0)
		disableTextField(document.wlanSetup.ctlband);	
	else{
		if(document.wlanSetup.chanwid.selectedIndex == "0")
 			disableTextField(document.wlanSetup.ctlband);	
		else if(document.wlanSetup.chanwid.selectedIndex == "2" && (band_value & 64))
 			disableTextField(document.wlanSetup.ctlband);
 		else
			enableTextField(document.wlanSetup.ctlband);		
	}

	if((wlan_support_8812e==1) && (chan_number > 14)) //8812
		disableTextField(document.wlanSetup.ctlband);

	showchannelbound_updated(band_value, 1);
}

function updateChannelBound()
{
	var band = parseInt(document.wlanSetup.band.value, 10) + 1;
	var bound = document.wlanSetup.chanwid.selectedIndex;	/* 0:20Mhz, 1:40Mhz, 2:80Mhz, 3:160Mhz */
	var adjust;
	var idx_value= document.wlanSetup.band.selectedIndex;

	/* band:
	   bit 0 == 802.11b, bit 1 == 802.11g,
	   bit 2 == 802.11a, bit 3 == 802.11n
	*/

	/* 802.11n/802.11ax */
	adjust = (band & (8|128)) ? bound : 0;

	if(band & 128){
		if(_Band2G5GSupport[0] == 2) {//5G
			showChannel5G(adjust);
			document.wlanSetup.chan.disabled = false;
		}
		else{
			adjust = (adjust != 0) ? 1 : 0;
			showChannel2G(band, adjust);
			document.wlanSetup.chan.disabled = false;
		}
	}
	else if (band & 4 || (band == 8 && idx_value == 1) || (band  & 64)) {
		/* Tsai: 802.11a and 802.11n and 802.11ac */
		showChannel5G(adjust);
		document.wlanSetup.chan.disabled = false;
	} else {
		/* Tsai: 802.11b, 802.11g and 802.11n */
		adjust = (adjust != 0) ? 1 : 0;
		showChannel2G(band, adjust);
		document.wlanSetup.chan.disabled = false;
	}
}

function showChannel5G(bound_40)
{
	var chan, idx = 0;

	/* Tsai: remove all options under chan */
	document.wlanSetup.chan.length = 0;

	if (dfs_enable == 1)		
			document.wlanSetup.chan.options[idx++] = new Option("Auto", 0, false, 0 == wlan_channel);      //Use DFS but not show "Auto(DFS)"
	else
			document.wlanSetup.chan.options[idx++] = new Option("Auto", 0, false, 0 == wlan_channel);


	if(wlan_support_8812e ==1)
	{
		var bound = document.wlanSetup.chanwid.selectedIndex;
		var channel_list;
		var chan, chan_pair, i, ii, iii, iiii, found; 


		if(regDomain==8) //MKK1
		{
			channel_list = channel_list_5g_dfs[regDomain];
			
			if(bound <= 2){
				for(i=0; i<channel_list.length; i++){
					if(bound != 0 && channel_list[i] == 165) // channel 165 only exist 20M channel bandwidth
						break;
					chan = channel_list[i];
					document.wlanSetup.chan.options[idx] = new Option(chan, chan, false, chan == wlan_channel);
					idx++;
				}
			}
			
		}
		else{

			channel_list = channel_list_5g_dfs[regDomain];
			
			for (i=0; i<channel_list.length; i++) {
				
					chan = channel_list[i];
								
					if(regDomain != 16 && regDomain != 11)
						if((dfs_enable == 0) && (chan >= 52) && (chan <= 144))
							continue;

               		if(regDomain == 11)
                		if((dfs_enable == 0) && (chan >= 100) && (chan <= 140))
                    		continue;

					if(regDomain != 16){
						if(bound==1){ //40M
							for(ii=0; ii<channel_list_5g_dfs[16].length; ii++){
								if(chan == channel_list_5g_dfs[16][ii])
									break;
							}
							if(ii%2==0)
								chan_pair = channel_list_5g_dfs[16][ii+1];
							else
								chan_pair = channel_list_5g_dfs[16][ii-1];
							
							found = 0;
							for(ii=0; ii<channel_list.length; ii++){
								if(chan_pair == channel_list[ii]){
									found = 1;
									break;
								}
							}
							if(found == 0)
								chan=0;
						}
						else if(bound==2){ //80M
							for(ii=0; ii<channel_list_5g_dfs[16].length; ii++){
								if(chan == channel_list_5g_dfs[16][ii])
									break;
							}
							for(iii=(ii-(ii%4)); iii<((ii-(ii%4)+3)) ; iii++)
							{
								found = 0;
								chan_pair = channel_list_5g_dfs[16][iii];
								for(iiii=0; iiii<channel_list.length; iiii++){
									if(chan_pair == channel_list[iiii]){
										found = 1;
										break;
									}
								}
								if(found==0){
									chan=0;
									break;
								}
							}
						}
						else if(bound==3){ //160M
						if(chan >= 132)
								continue;
							for(ii=0; ii<channel_list_5g_dfs[16].length; ii++){
								if(chan == channel_list_5g_dfs[16][ii])
									break;
							}
							for(iii=(ii-(ii%8)); iii<((ii-(ii%8)+7)) ; iii++)
							{
								found = 0;
								chan_pair = channel_list_5g_dfs[16][iii];
								for(iiii=0; iiii<channel_list.length; iiii++){
									if(chan_pair == channel_list[iiii]){
										found = 1;
										break;
									}
								}
								if(found==0){
									chan=0;
									break;
								}
							}
						}
					}

					if(chan!=0){
						document.wlanSetup.chan.options[idx] = new Option(chan, chan, false, chan == wlan_channel);
						idx++;
					}
			}
		}
	/*
		var bound = document.wlanSetup.chanwid.selectedIndex;
		var channel_list;
		if(dfs_enable == 1) // use dfs channel
			channel_list = channel_list_5g_dfs[regDomain];
		else
			channel_list = channel_list_5g[regDomain];

		for (chan = 0; chan < channel_list.length; idx ++, chan ++) {
			if(bound != 0 && channel_list[chan] == 165) // channel 165 only exist 20M channel bandwidth
				break;
			document.wlanSetup.chan.options[idx] = new Option(channel_list[chan], channel_list[chan], false, false);
			if (channel_list[chan] == defaultChan) {
				document.wlanSetup.chan.selectedIndex = idx;
				defChanIdx = idx;
			}
		}
	*/
	/*
		var bound = document.wlanSetup.chanwid.selectedIndex;
		var inc_scale;
		var chan_end;
		
		inc_scale = 4;
		chan_str = 36;

		if (dfs_enable == 1)
			chan_end = 64;
		else
			chan_end = 48;

		for (chan = chan_str; chan <= chan_end; idx ++, chan += inc_scale) {
			document.wlanSetup.chan.options[idx] = new Option(chan, chan, false, false);
			if (chan == defaultChan) {
				document.wlanSetup.chan.selectedIndex = idx;
				defChanIdx = idx;
			}
		}
		if (dfs_enable == 1)
		{
			chan_str = 149;
			chan_end = 161;
			var bound = document.wlanSetup.chanwid.selectedIndex;
			if(bound == 0) // 20MHz
				chan_end = 165;
		
			for (chan = chan_str; chan <= chan_end; idx ++, chan += inc_scale) {
				document.wlanSetup.chan.options[idx] = new Option(chan, chan, false, false);
				if (chan == defaultChan) {
					document.wlanSetup.chan.selectedIndex = idx;
					defChanIdx = idx;
				}
			}
		}
	*/
	}
	else
	if (regDomain == 6) {	// MKK
		for (chan = 34; chan <= 64; chan += 2) {
			if ((chan == 50) || (chan == 54) || (chan == 58) || (chan == 62)) {
				continue;
			}

			document.wlanSetup.chan.options[idx++] = new Option(chan, chan, false, chan == wlan_channel);
		}
	} else {
		var start, end;

		if (bound_40 == 1) {
			var sideBand = document.wlanSetup.ctlband.selectedIndex;

			if (sideBand == 0) {	// upper
				start = 40;
				end = 64;
			} else {		// lower
				start = 36;
				end = 60;
			}
		} else {
			start = 36;
			end = 64;
		}

		for (chan = start; chan <= end; chan += (4 * (bound_40 + 1))) {
			document.wlanSetup.chan.options[idx++] = new Option(chan, chan, false, chan == wlan_channel);
		}
	}
}

function showChannel2G(band, bound_40)
{
	var start = 0, end = 0, idx = 0;

	/* band:
	   bit 0 == 802.11b, bit 1 == 802.11g,
	   bit 2 == 802.11a, bit 3 == 802.11n
	*/

	if (regDomain == 1 || regDomain == 2) {
		start = 1;
		end = 11;
	} else if (regDomain == 3) {
		start = 1;
		end = 13;
	} else if (regDomain == 4) {
		start = 1;
		end = 13;
	} else if (regDomain == 5) {
		start = 10;
		end = 13;
	} else if (regDomain == 6) {
		start = 1;
		end = 14;
	} else if (regDomain == 7) {
		start = 3;
		end = 13;
	} else if (regDomain == 8 || regDomain == 9 || regDomain == 10) {
		start = 1;
		end = 14;
	} else if (regDomain == 11) {
		start = 1;
		end = 11;
	} else if (regDomain == 12) {
		start = 1;
		end = 13;
	} else if (regDomain == 13) {
		start = 1;
		end = 13;
	} else if (regDomain == 14) {
		start = 1;
		end = 14;
	} else if (regDomain == 15) {
		start = 1;
		end = 13;
	} else if (regDomain == 16) {
		start = 1;
		end = 14;
	} else {		//wrong regDomain ?
		start = 1;
		end = 11;
	}

	/* 802.11n/802.11ax */
	if ((band & 8) || (band & 128)) {
		if (bound_40 == 1) {
			var sideBand = document.wlanSetup.ctlband.selectedIndex;

			if (regDomain == 5) {
				if (sideBand == 0) {	//upper
					start = 13;
					end = 13;
				} else {		//lower
					start = 10;
					end = 10;
				}
			} else {
				if(sideBand == 0){  //upper
					start = start+4;
					if(end == 14)
						end = 13			
					
				}else{ //lower
					if(end == 14)
						end = 13;
					end = end-4;
				}
			}
		}
	}

	/* Tsai: remove all options under chan */
	document.wlanSetup.chan.length = 0;

	document.wlanSetup.chan.options[idx++] = new Option("Auto", 0, false, 0 == wlan_channel);

	for (chan = start; chan <= end; chan++) {
		document.wlanSetup.chan.options[idx++] = new Option(chan, chan, false, chan == wlan_channel);
	}
}

function updateBand(ssid_idx, band_root, band)
{
	var idx=0;
	var select_idx = 0;   //root index
	var Band2G5GSupport = _Band2G5GSupport[select_idx];

	document.wlanSetup.band.length = 0;

	if(ssid_idx == 0 || wlan_use_vap_as_ssid1)
	{
		if(Band2G5GSupport == 2 || wlBandMode == 1) // 2:PHYBAND_5G 1:BANDMODESIGNLE
		{
			document.wlanSetup.band.options[idx++] = new Option("802.11a", "3", false, false);
	        document.wlanSetup.band.options[idx++] = new Option("802.11n/a混合", "11", false, false);

			if(wlan_support_8812e==1){
				//document.wlanSetup.band.options[idx++] = new Option("802.11ac/n/a混合", "75", false, false); //8812
				document.wlanSetup.band.options[idx++] = new Option("802.11ac", "75", false, false); //8812 ; show ac but still ac/n/a
			}
			if(wlan_support_11ax==1){
				document.wlanSetup.band.options[idx++] = new Option("802.11ax", "203", false, false); //a/n/ac/ax
			}
		}

		if(Band2G5GSupport == 1 || wlBandMode == 1) // 1:PHYBAND_2G 1:BANDMODESIGNLE
		{
			if(wlan_support_11ax==1){
				document.wlanSetup.band.options[idx++] = new Option("802.11ax", "138", false, false); //b/g/n/ax
			}

			document.wlanSetup.band.options[idx++] = new Option("802.11b/g/n 混合", "10", false, false);
			document.wlanSetup.band.options[idx++] = new Option("802.11b/g 混合", "2", false, false);
			document.wlanSetup.band.options[idx++] = new Option("802.11n", "7", false, false);
			document.wlanSetup.band.options[idx++] = new Option("802.11g", "1", false, false);
			document.wlanSetup.band.options[idx++] = new Option("802.11b", "0", false, false);
		}
	}
	else
	{
		if(Band2G5GSupport == 2 || wlBandMode == 1) // 2:PHYBAND_5G 1:BANDMODESIGNLE
		{
			if(band_root==3)
				document.wlanSetup.band.options[idx++] = new Option("802.11a", "3", false, false);
			else if(band_root==11){
				document.wlanSetup.band.options[idx++] = new Option("802.11a", "3", false, false);
				document.wlanSetup.band.options[idx++] = new Option("802.11n/a混合", "11", false, false);
			}

			if(wlan_support_8812e==1){
				if(band_root==75){
					document.wlanSetup.band.options[idx++] = new Option("802.11a", "3", false, false);
					document.wlanSetup.band.options[idx++] = new Option("802.11n/a混合", "11", false, false);
					//document.wlanSetup.band.options[idx++] = new Option("802.11ac/n/a混合", "75", false, false); //8812
					document.wlanSetup.band.options[idx++] = new Option("802.11ac", "75", false, false); //8812 ; show ac but still ac/n/a
				}
			}

			if(wlan_support_11ax==1){
				if(band_root==203){
					document.wlanSetup.band.options[idx++] = new Option("802.11a", "3", false, false);
					document.wlanSetup.band.options[idx++] = new Option("802.11n/a混合", "11", false, false);
					//document.wlanSetup.band.options[idx++] = new Option("802.11ac/n/a混合", "75", false, false); //8812
					document.wlanSetup.band.options[idx++] = new Option("802.11ac", "75", false, false); //8812 ; show ac but still ac/n/a
					document.wlanSetup.band.options[idx++] = new Option("802.11ax", "203", false, false); //a/n/ac/ax
				}
			}
		}

		if(Band2G5GSupport == 1 || wlBandMode == 1) // 1:PHYBAND_2G 1:BANDMODESIGNLE
		{
			if(band_root==0)
				document.wlanSetup.band.options[idx++] = new Option("802.11b", "0", false, false);
			else if(band_root==1)
				document.wlanSetup.band.options[idx++] = new Option("802.11g", "1", false, false);
			else if(band_root==2){
				document.wlanSetup.band.options[idx++] = new Option("802.11b/g 混合", "2", false, false);
				document.wlanSetup.band.options[idx++] = new Option("802.11g", "1", false, false);
				document.wlanSetup.band.options[idx++] = new Option("802.11b", "0", false, false);
			}
			else if(band_root==7)
				document.wlanSetup.band.options[idx++] = new Option("802.11n", "7", false, false);
			else if(band_root==10){
				document.wlanSetup.band.options[idx++] = new Option("802.11b/g/n 混合", "10", false, false);
				document.wlanSetup.band.options[idx++] = new Option("802.11b/g 混合", "2", false, false);
				document.wlanSetup.band.options[idx++] = new Option("802.11n", "7", false, false);
				document.wlanSetup.band.options[idx++] = new Option("802.11g", "1", false, false);
				document.wlanSetup.band.options[idx++] = new Option("802.11b", "0", false, false);
			}

			if(wlan_support_11ax==1){
				if(band_root==138){
					document.wlanSetup.band.options[idx++] = new Option("802.11ax", "138", false, false); //b/g/n/ax
					document.wlanSetup.band.options[idx++] = new Option("802.11b/g/n 混合", "10", false, false);
					document.wlanSetup.band.options[idx++] = new Option("802.11b/g 混合", "2", false, false);
					document.wlanSetup.band.options[idx++] = new Option("802.11n", "7", false, false);
					document.wlanSetup.band.options[idx++] = new Option("802.11g", "1", false, false);
					document.wlanSetup.band.options[idx++] = new Option("802.11b", "0", false, false);
				}
			}
		}
	}

	if (band > band_root)
      band = band_root;

	for (idx = 0; idx < document.wlanSetup.band.length; idx++) {
		if (document.wlanSetup.band.options[idx].value == band) {
				document.wlanSetup.band.selectedIndex = idx;
				break;
		}
	}

	if(easymesh_role == 2)
		document.wlanSetup.band.disabled = true;
}

function showcontrolsideband_updated(band, idx_value)
{
	var idx=0;
	var i;
  	var controlsideband_idx = document.wlanSetup.ctlband.selectedIndex;
	var controlsideband_str = document.wlanSetup.ctlband.options[controlsideband_idx].value;

	document.wlanSetup.ctlband.length = 0;

	if((wlan_support_8812e ==1 && ((band==8 && idx_value==1) || band ==12 || band==64 || band==72 || band ==76)) || is_11ax_5g(band) )
	{
		document.wlanSetup.ctlband.options[idx++] = new Option("Auto", "0", false, false);
		document.wlanSetup.ctlband.options[idx++] = new Option("Auto", "1", false, false);
  	}
  	else
	{
			document.wlanSetup.ctlband.options[idx++] = new Option("上偏", "0", false, false);
			document.wlanSetup.ctlband.options[idx++] = new Option("下偏", "1", false, false);
			//document.wlanSetup.ctlband.options[idx++] = new Option("Upper", "0", false, false);
			//document.wlanSetup.ctlband.options[idx++] = new Option("Lower", "1", false, false);
  	}
  	document.wlanSetup.ctlband.length = idx;
 
	//document.wlanSetup.ctlband.selectedIndex = controlsideband_idx;

	for (i=0; i<idx; i++) {
		if(controlsideband_str == document.wlanSetup.ctlband.options[i].value)
			document.wlanSetup.ctlband.selectedIndex = i;
	}
}


function showchannelbound_updated(band, byHand)
{
	var idx=0;
	var i;
	var channelbound_idx;
//	var channelbound_str = document.wlanSetup.chanwid.options[channelbound_idx].value;
	var idx_value = document.wlanSetup.band.selectedIndex;
	var chan_value = byHand? parseInt(document.wlanSetup.chan.value, 10) : _chan[ssid_idx_now];

	if(byHand)
		channelbound_idx = document.wlanSetup.chanwid.selectedIndex;
	else
		channelbound_idx = _chanwid[ssid_idx_now]; 

	document.wlanSetup.chanwid.length = 0;

	document.wlanSetup.chanwid.options[idx++] = new Option("20", "0", false, false);
	if((chan_value != 165) && (band >= 8))
		document.wlanSetup.chanwid.options[idx++] = new Option("40", "1", false, false);

	if (band & 4 || (band == 8 && idx_value == 1) || (band & 64) || is_11ax_5g(band)) {
		if(((band & 64) || is_11ax_5g(band)) && (chan_value != 165))
			document.wlanSetup.chanwid.options[idx++] = new Option("80", "2", false, false);
		if(wlan_support_160M == 1)
			document.wlanSetup.chanwid.options[idx++] = new Option("160", "3", false, false);
	}
	else if(band >= 8){
		document.wlanSetup.chanwid.options[idx++] = new Option("20/40", "2", false, false);
	}
	
 	document.wlanSetup.chanwid.length = idx;
 
	if(channelbound_idx > (idx-1))
		document.wlanSetup.chanwid.selectedIndex = idx - 1;
	else
		document.wlanSetup.chanwid.selectedIndex = _chanwid[ssid_idx_now];

	if(document.wlanSetup.chanwid.selectedIndex == -1)
		document.wlanSetup.chanwid.selectedIndex = idx - 1;

/*		
	if( document.wlanSetup.band.selectedIndex==1 && _chanwid[ssid_idx_now]==1 )
	{
		document.wlanSetup.chanwid.selectedIndex = 1;
	}
*/
}


function wlRatePriorCbClick(cb) 
{
	
	var status = cb.checked;
	var idx = ssid_idx_now;

	with (document.wlanSetup) {
		band.disabled = status? true : false;
		chanwid.disabled = status? true : false;
		if(status){
			if(_Band2G5GSupport[idx]==2)
				updateBand(idx, _band[0], 63); //ac
			else
				updateBand(idx, _band[0], 7);
			get_rate(_txRate[idx]);
			chanwid.selectedIndex = 2;
			updateChannel(true);
		}
		else{
			updateBand(idx, _band[0], _band[idx]);
			get_rate(_txRate[idx]);
			updateChannel(false);
		}
  	}
		
}


function showtxpower_updated(band, value, value_high)
{
	var idx=0;
	var idx_value = document.wlanSetup.band.selectedIndex;
	var i;

	document.wlanSetup.txpower.length = 0;
	if(wlan_txpower_high_enable){
		if (band & 4 || (band == 8 && idx_value == 1) || (band & 64) || is_11ax_5g(band)){
			document.wlanSetup.txpower.options[idx++] = new Option("100%", "0", false, false);
			document.wlanSetup.txpower.options[idx++] = new Option("70%", "1", false, false);
			document.wlanSetup.txpower.options[idx++] = new Option("50%", "2", false, false);
			document.wlanSetup.txpower.options[idx++] = new Option("35%", "3", false, false);
			document.wlanSetup.txpower.options[idx++] = new Option("15%", "4", false, false);
		}
		else{
			document.wlanSetup.txpower.options[idx++] = new Option("200%", "5", false, false);
			document.wlanSetup.txpower.options[idx++] = new Option("100%", "0", false, false);
			document.wlanSetup.txpower.options[idx++] = new Option("70%", "1", false, false);
			document.wlanSetup.txpower.options[idx++] = new Option("50%", "2", false, false);
			document.wlanSetup.txpower.options[idx++] = new Option("35%", "3", false, false);
			document.wlanSetup.txpower.options[idx++] = new Option("15%", "4", false, false);
			if(value == 0 && value_high == 1){
				value = 5;
			}
		}
	}
	else if(wlan_show_andlink_txpower){
		document.wlanSetup.txpower.options[idx++] = new Option("100%", "0", false, false);
		document.wlanSetup.txpower.options[idx++] = new Option("10%", "1", false, false);
		document.wlanSetup.txpower.options[idx++] = new Option("20%", "2", false, false);
		document.wlanSetup.txpower.options[idx++] = new Option("30%", "3", false, false);
		document.wlanSetup.txpower.options[idx++] = new Option("40%", "4", false, false);
		document.wlanSetup.txpower.options[idx++] = new Option("50%", "5", false, false);
		document.wlanSetup.txpower.options[idx++] = new Option("60%", "6", false, false);
		document.wlanSetup.txpower.options[idx++] = new Option("70%", "7", false, false);
		document.wlanSetup.txpower.options[idx++] = new Option("80%", "8", false, false);
		document.wlanSetup.txpower.options[idx++] = new Option("90%", "9", false, false);
	}
	else{
		document.wlanSetup.txpower.options[idx++] = new Option("100%", "0", false, false);
		document.wlanSetup.txpower.options[idx++] = new Option("80%", "1", false, false);
		document.wlanSetup.txpower.options[idx++] = new Option("60%", "2", false, false);
		document.wlanSetup.txpower.options[idx++] = new Option("40%", "3", false, false);
		document.wlanSetup.txpower.options[idx++] = new Option("20%", "4", false, false);
	}
	document.wlanSetup.txpower.length = idx;
	
	for (i=0; i<idx; i++) {
		if(value == document.wlanSetup.txpower.options[i].value)
			document.wlanSetup.txpower.selectedIndex = i;
	}
}

function set_all_read_only(formobj)
{
	var obj;
	var i;
	if (formobj.elements.length)
	{
		for(i=0; i<formobj.elements.length; i++)
		{
			obj=formobj[i];
			obj.disabled = true;
		}
	}
}

function BandSelected(index)
{
	var chan_selIdx = 0;
	
	document.wlanSetup.band.value = _band[index];
//	document.wlanSetup.elements["wlan_idx"].value = 0;
/*
	document.wlanSetup.wlSsidIdx.length = 0;

	if(index==0 || index==2)
	{
		document.wlanSetup.wlSsidIdx.options[0] = new Option("SSID1", "0", false, false);
		if(user_mode &&(ssid2_enable==1||ssid2_only_enable==1))
		{
			document.wlanSetup.wlSsidIdx.options[1] = new Option("SSID2", "1", false, false);
			document.wlanSetup.wlSsidIdx.length = 2;
		}
		else
			document.wlanSetup.wlSsidIdx.length = 1;
			
		document.wlanSetup.wlSsidIdx.selectedIndex = 0;
		if(index==2)
			document.wlanSetup.wlSsidIdx.selectedIndex = 1;
	}
	else
	{
		document.wlanSetup.wlSsidIdx.options[0] = new Option("SSID5", "0", false, false);
		document.wlanSetup.wlSsidIdx.length = 1;
	}
*/
	
	if(wlan_sta_control==1 && index==1)
		document.wlanSetup.ssid.disabled = true;
	else
		document.wlanSetup.ssid.disabled = false;
	document.wlanSetup.ssid.value = unescapeHTML(_ssid[index]);
	document.getElementById('cur_wlChannel').innerHTML = '当前信道: '+ _wlCurrentChannel[index];
	document.wlanSetup.hiddenSSID.checked = _hiddenSSID[index];
	document.wlanSetup.chanwid.selectedIndex = _chanwid[index];
	document.wlanSetup.ctlband.selectedIndex = _ctlband[index];
	document.wlanSetup.shortGI0.selectedIndex = _shortGI0[index];
	document.wlanSetup.defaultKeyidx.selectedIndex = _defaultKeyidx[index];
			
	if(document.wlanSetup.elements.namedItem("dot11kEnabled")!= null)	
		document.wlanSetup.dot11kEnabled[_wlan_11k[index]==0?1:0].checked = true;
	if(document.wlanSetup.elements.namedItem("dot11vEnabled")!= null){
		document.wlanSetup.dot11vEnabled[_wlan_11v[index]==0?1:0].checked = true;
		document.getElementById("dot11v").style.display = _wlan_11k[index]? "" : "none";
	}
	document.wlanSetup.enableSSID.checked = _wlanEnabled[index]? true: false;
	
	txrate = _txRate[index];
	auto = _auto[index];
	updateBand(index, _band[0], _band[index]);
	get_rate(txrate);
	updatePage(false);

	showtxpower_updated(_band[index], _txpower[index], _txpower_high[index]);

	/*var status = _wlanEnabled[index];*/
	var status = 1;  
	var band_value = parseInt(document.wlanSetup.band.value, 10) + 1;

	with (document.wlanSetup) {
		wlSecInfo.style.display = status ? "block" : "none";
		optionfor11n.style.display = (status && (band_value >= 8)) ? "block" : "none";
		ShortGI.style.display = (status && (band_value >= 8)) ? "" : "none";
		//if(_Band2G5GSupport[index]==2) //5G
		//	SpeedID.style.display = (status && (band_value != 4)) ? "" : "none";
		//else
		//	SpeedID.style.display = (status && ((band_value == 8)||(band_value == 11))) ? "" : "none";
		//SpeedIDup.style.display = (status && (band <= 3)) ? "" : "none";
		adminWlinfo.style.display = status ? "block" : "none";
		adminWlinfo_1.style.display = status ? "block" : "none";

		wlRatePrior.style.display = wlan_rate_prior_enable ? "block" : "none";
		wlanRatePrior.checked = _wlan_rate_prior[index];
		if(wlan_rate_prior_enable == 1 && _wlan_rate_prior[index]==1){
			band.disabled = true;
			if(_Band2G5GSupport[index]==2)
				updateBand(index, _band[0], 63); //ac
			else
				updateBand(index, _band[0], 7);
			get_rate(txrate);
			chanwid.disabled = true;
			chanwid.selectedIndex = 2;
			updateChannel(true);
		}
		else{
			band.disabled = false;
			chanwid.disabled = false;
		}
		//2017.10.18 
		//wlBand.style.display = user_mode ? "" : "none";
		//ShortGI.style.display = user_mode ? "" : "none";
		if(wlan_band_config_mbssid == 1)
			wlBand.style.display = "";
		else
			wlBand.style.display = (index == 0)? "":"none";

		ShortGI.style.display = "";
		beaconInterval.value = _wlan_beacon_interval[index];
		dtimPeriod.value = _wlan_dtim_period[index];
/*
		if(_Band2G5GSupport[index]==2){ //5G
			for (chan_selIdx=0; chan_selIdx<chan.length; chan_selIdx++) {
				if(chan.options[chan_selIdx].value == _chan[index])
				{
					chan.selectedIndex = chan_selIdx;
					break;
				}
			}
		}
		else{
			if(wlan_support_11ax == 0 && band.selectedIndex!=0 && band.selectedIndex!=2)
				chan.selectedIndex = _chan[index];
			else if(wlan_support_11ax == 1 && band.selectedIndex!=0 && band.selectedIndex!=1 && band.selectedIndex!=3)
				chan.selectedIndex = _chan[index];
			else
			{
				for (chan_selIdx=0; chan_selIdx<chan.length; chan_selIdx++) {
					if(chan.options[chan_selIdx].value == _chan[index])
					{
						chan.selectedIndex = chan_selIdx;
						break;
					}
				}
			}
		}
*/
  	}

	if(is_11ax_5g(band_value)){
		//get_by_id("control-band-id-2").style.display = "none";
	}
	else if(_Band2G5GSupport[index] == 1) //2G
		get_by_id("control-band-id-2").style.display = "";

	if(wlan_index != 0)
		get_by_id("wlprefer_band").style.display = "none";

	document.wlanSetup.band_steering_enable.checked = wlan_band_steering_enable;
	document.wlanSetup.band_steering_enable.value = wlan_band_steering_enable ? "ON" : "OFF";

	if(wlan_band_steering_prefer_idx == 0 || wlan_band_steering_prefer_idx == 1){
		if(wlan_band_steering_prefer_idx != wlan_index)
			wldisabled_ssid_encrypt(1);
	}

	if(easymesh_role == 2){
		set_all_read_only(document.forms[0]);
		document.wlanSetup.showpasswd.disabled = false;
	}
}

function update_wps(form, enable)
{
	if(enable){
		enableCheckBox(form.elements["disableWPS"]);
		enableTextField(form.elements["localPin"]);
	}
	else{
		disableCheckBox(form.elements["disableWPS"]);
		disableTextField(form.elements["localPin"]);
	}
}

function update_wep_key(form, key1, key2, key3, key4)
{
	form.key0.value = key1;
	form.key1.value = key2;
	form.key2.value = key3;
	form.key3.value = key4;
}

function onChangeWepKey(form)
{
	index = ssid_idx_now;
	if( (form.format0.value != (_wepKeyFormat[index]+1))
		|| (form.length0.value != _wepLen[index]) )
	{
		form.key0.value = "";
		form.key1.value = "";
		form.key2.value = "";
		form.key3.value = "";
	}
	else{
		update_wep_key(form, unescapeHTML(_wep_key1[index]), unescapeHTML(_wep_key2[index]), unescapeHTML(_wep_key3[index]), unescapeHTML(_wep_key4[index]));
	}
}

function update_ssid_info()
{
	with (document.wlanSetup) {

		ssid_idx_now = wlSsidIdx.value;
		get_by_id("ssid_idx").value = wlSsidIdx.value;
		BandSelected(ssid_idx_now);
		SSIDSelected(ssid_idx_now);

		if(ssid_idx_now == 0)
		{
			setting_wps.style.display = "";
			update_wps(document.wlanSetup, 1);
			DtimPeriodInfo.style.display = "";
		}
		else
		{
			setting_wps.style.display = "none";
			update_wps(document.wlanSetup, 0);
			DtimPeriodInfo.style.display = "none";
		}
/*
		if(wlSsidIdx.selectedIndex == 0)	 //SSID1
		{
			ssid_idx_now = 0;
			get_by_id("ssid_idx").value = 0;	
			window.location.reload();
			update_wps(document.wlanSetup, 1);
		}
		else                                 //SSID2
		{
			ssid_idx_now = 2;
			get_by_id("ssid_idx").value = 2; 
			setting_wps.style.display = "none";
			BandSelected(2);
			SSIDSelected(1);
			
			form = document.wlanSetup;
			form.key0.value = "<% getInfo("wlanS2WEPKey1"); %>";
			form.key1.value = "<% getInfo("wlanS2WEPKey2"); %>";
			form.key2.value = "<% getInfo("wlanS2WEPKey3"); %>";
			form.key3.value = "<% getInfo("wlanS2WEPKey4"); %>";

			update_wps(document.wlanSetup, 0);
		}
*/
	}
}

function showPassWord(type)
{
	var x;

	if(type==="wapi")
		x = document.getElementById("wapipskValue");
	else
		x = document.getElementById("wpapsk");

	if (x.type === "password") {
		x.type = "text";
	} else {
		x.type = "password";
	}

}

function hidePassWord()
{
	var x;

	x = document.getElementById("showpasswd");
	if (x.checked == true) {
		showPassWord("wpa");
		x.checked = false;
	}

	x = document.getElementById("showpasswd1");
	if (x.checked == true) {
		showPassWord("wapi");
		x.checked = false;
	}
}

//wps function start

var wps_warn_msg3="PIN 已产生, 请按下确定钮来储存设定及套用变更.";

function genPinClicked(form)
{
	var num_str="1";
	var rand_no;
	var num;

	while (num_str.length != 7) {
		rand_no = Math.random()*1000000000;	
		num = parseInt(rand_no, 10);
		num = num%10000000;
		num_str = num.toString();
	}
	
	num = num*10 + compute_pin_checksum(num);
	num = parseInt(num, 10);	
	form.elements["localPin"].value = num; 
	alert(wps_warn_msg3);
}

function saveChangesWPS(form)
{
	var str = form.elements["localPin"].value;
	form.elements["localPin"].value = str.replace(/[(\s)-]/g, "");
	
	ret = check_pin_code(form.elements["localPin"].value);
	if (ret == 1) {
		alert('PIN 的长度无效!设备 PIN 通常是八个数字长。');
		form.localPin.focus();
		return false;
	}
	else if (ret == 2) {
		alert('PIN 无效!设备 PIN 必须是数字。');
		form.localPin.focus();		
		return false;
	}
	else if (ret == 3) {
		alert('PIN 无效!校验和错误。');
		form.localPin.focus();		
		return false;
	}
	return true;
}

function wps_settings_check()
{
	with (document.wlanSetup){
		if(ssid_idx_now == 0){
			if (check_wps_enc(security_method.value, 0, 2, hiddenSSID.checked, ciphersuite.value , wpa2ciphersuite.value, wps20, wpa3_disable_wps)){
				setting_wps.style.display = "none";
			}
			else{
				setting_wps.style.display = "";
			}
		}
	}
}
//wps function end
function checkChange(cb)
{
	var status = cb.checked;
	with (document.wlanSetup) {
		band_steering_enable.value = status ? "ON" : "OFF";
		if(wlan_band_steering_prefer_idx == 0 || wlan_band_steering_prefer_idx == 1){
			if(wlan_band_steering_prefer_idx != wlan_index)
				wldisabled_ssid_encrypt(status);
		}
	}
}
</script>
</head>
   
<!-------------------------------------------------------------------------------------->
<!--主页代码-->

<body topmargin="0" leftmargin="0" marginwidth="0" marginheight="0" alink="#000000" link="#000000" vlink="#000000" onload="BandSelected(0)">
	<blockquote>
	<DIV align="left" style="padding-left:20px; padding-top:10px"><table>
	<form action=/boaform/admin/formWlanSetup method="post" name="wlanSetup">
	<table border="0" cellpadding="4" cellspacing="0">
		<tr>
			<td>功能开关</td>
			<td valign="middle" align="center" width="30" height="30">
				<input type='checkbox' name='wlanEnabled' onClick='wlSecCbClick(this);' value="ON"></td>
		</tr>
	</table>
	<br>
	<div id='wlSecAll'>
	<% checkWrite("WLAN_BAND_STEERING_START"); %>
	<table width="400" border="0" cellpadding="0" cellspacing="4">
		<tr id="wlprefer_band">
			<td width="45%">双频合一:</td>
			<td valign="middle" width="30" height="30">
				<input type='checkbox' name='band_steering_enable' onChange="checkChange(this)" value="OFF">
			</td>
		</tr>
	</table>
	<% checkWrite("WLAN_BAND_STEERING_END"); %>
	<div id='wlSecInfoDualband' style="display:<% checkWrite("wlan_sta_control"); %>;">
		<table border=\"0\" cellpadding=\"4\" cellspacing=\"0\">
		<tr><td valign=\"middle\" align=\"center\" width=\"30\" height=\"30\">
		<input type='checkbox' name='wlanStaControl' onClick='' value=\"ON\"></td>
		<td>启用双频设定为相同的SSID (此功能启用时双频使用相同SSID及加密模式)</td></tr>
		</table>
	</div>
	<div id='wlSecInfo'>
	<table border="0" cellpadding="4" cellspacing="0" width="400">
		<tr id="wlRatePrior" style="display:none">
			<td valign="middle" align="center" width="30" height="30">
				<input type='checkbox' name='wlanRatePrior' onClick='wlRatePriorCbClick(this);' value="ON"></td>
			<td>启用速率优先</td>
		</tr>
	</table>
	<table border="0" cellpadding="4" cellspacing="0" width=400>
		<tr id="wlBand" style="display: none"> 
			<td width="45%">模式选择:</td>
			<td colspan="2">
				<select style="width: 180px" name=band size="1" onChange="updatePage(true); get_rate(txrate);">
					<% checkWrite("wlband"); %>
				</select>
				<!--<SCRIPT>updateBand(defaultBand);</SCRIPT>-->
			</td>
		</tr>
	</table>
	</div>
	<div id="adminWlinfo_1"  style="display:none">
	<table border="0" cellpadding="4" cellspacing="0" width="400">
		<tr>
			<td width="45%">信道选择:</td>
			<td><select style="width: 180px" name='chan' onChange="updateChan_selectedIndex()">
			</select></td>
			<td id='cur_wlChannel' width="26%" style="display: none">当前信道:
				<script language="javascript">
					document.writeln(cgi_wlCurrentChannel);
				</script>
			</td>
		</tr>
		<tr id="SpeedIDup" style="display:none"> 
			<td width="45%">速率:</td>
			<td colspan="2"><select style="width: 180px" size="1" name="txRateUp">
				<!--<SCRIPT>
					get_rate(txrate);
				</SCRIPT> -->
			</select></td> 
		</tr>
		<tr> 
			<td>发射功率调节:</td>
			<td colspan="2"><select style="width: 180px" name="txpower" size="1">
				<% checkWrite("txpower"); %> 
			</select></td> 
		</tr>
	</table>
	</div>
	<table border="0" cellpadding="4" cellspacing="0"  width="400">
		<tr>
			<td width="45%">SSID索引:</td>
			<td colspan="2"><select style="width: 180px" name="wlSsidIdx" onchange="update_ssid_info(); encrypChange();">
				<% checkWrite("wlshowSSIDidx"); %>
			</select></td>
		</tr>
	</table>
	<table border="0" cellpadding="2" cellspacing="0"  width="420">
		<tr>
			<td id="ssid_namep" width="44%">SSID名称:</td>
			<!--<td id="ssid_name" width="0%">CMCC-</td>-->
			<td><input size="10" style="WIDTH: 180px" name='ssid' maxlength="32" value="">
			<br><% checkWrite("PREFER_BAND_TIP_START"); %>（已开启双频合一功能）<% checkWrite("PREFER_BAND_TIP_END"); %>
			</td>
		</tr>
	</table>
	
	 <script>
         if(ssidpri_support==1){
			document.write('<table border="0" cellpadding="4" cellspacing="0" width="400">');
			document.write('<tr>');
			document.write('<td width="45%">SSID优先级:</td>');
			document.write('<td colspan="2"><select style="width: 180px" name="ssidpri" size="1">');
			document.write('<option value=\"0\">0</option>\n');
			document.write('<option value=\"1\">1</option>\n');
			document.write('<option value=\"2\">2</option>\n');
			document.write('<option value=\"3\">3</option>\n');
			document.write('<option value=\"4\">4</option>\n');			
			document.write('</select></td>');	
			document.write('</tr>');
			document.write('</table>');			
       }
       </script>
       
	<div id="optionfor11n" style="display:none">
	<table border="0" cellpadding="4" cellspacing="0" width="420">
		<tr id="ChannelMode">
			<td width="43%">频宽模式选择:</td>
			<td colspan="2"><select style="width: 180px" size="1" name="chanwid" onChange="updateChannel2()">
				<% checkWrite("wlchanwid"); %>
				</select>MHZ
			</td>
		</tr>
		<tr id="control-band-id-2" style="display:none">
			<!--<td width="43%" id="control-band-id-1">控制边带:</td>-->
			<td width="43%">扩展信道:</td>
			<td colspan="2"><select style="width: 180px" size="1" name="ctlband" onChange="updateChannelBound()">
				<option value="0">Upper</option>
				<option value="1">Lower</option>     		
				</select>
			</td> 
		</tr> 
	</table>
	</div>
	<div id="adminWlinfo"  style="display:none">
	<table border="0" cellpadding="4" cellspacing="0" width="400">
		<tr id="SpeedID"> 
			<td width="45%">速率:</td>
			<td colspan="2"><select style="width: 180px" size="1" name="txRate">
				<!--<SCRIPT>
					get_rate(txrate);
				</SCRIPT> -->
			</select></td> 
		</tr>
		<tr id="ShortGI">
			<td width="45%">保护间隔:</td> 
			<td colspan="2">
				<select style="width: 180px" size="1" name="shortGI0">
				<% checkWrite("wlshortGI0"); %>
				</select>
			</td>
		</tr>
		<tr>
			<td>Beacon信标帧发送间隔:</td>
			<td colspan="2">
			<input size="10" style="WIDTH: 80px" type='text' name="beaconInterval" size="10" maxlength="4">
			(范围: <% checkWrite("min_beacon_interval"); %>~1024)
			</td>
		</tr>
		<tr id='DtimPeriodInfo'>
			<td>DTIM间隔:</td>
			<td colspan="2">
			<input size="10" style="WIDTH: 80px" type='text' name="dtimPeriod" size="5" maxlength="3">
			(范围: 1~255)
			</td>
		</tr>		
		<tr>
			<td width="45%">SSID使能:</td>
			<td valign="middle" width="30" height="30">
				<input type='checkbox' name='enableSSID' value="ON"></td>
		</tr>
		<tr>
			<td>广播取消:</td>
			<td valign="middle" width="30" height="30">
				<input type='checkbox' name='hiddenSSID' id='hiddenSSID' value="ON" onChange="wps_settings_check();"></td>
		</tr>
	</table>          
	</div> 	
			<input type="hidden" name="basicrates" value=0>
			<input type="hidden" name="operrates" value=0>
		<script>
				<% initPage("wle8basic"); %>
		</script>
	<table border="0" cellpadding="0" cellspacing="0" width="400">
		<input type=hidden name="isNmode" value=0>
		<tr>
			<td width="35%" style="display:none;"> SSID索引: </td>
			<td style="display:none;"><select name="wpaSSID">
				<option value="0">SSID1</option>
				<!--% SSID_select %-->
			</select></td>
		</tr>
		<tr>
			<td>
				<table width="400" border="0" cellpadding="4" cellspacing="0">	
						<td width="45%">安全设置:</td>
						<td colspan="2"><select style="width: 180px" size="1" id="security_method" name="security_method" onChange="show_authentication(); encrypChange();  get_rate(txrate);">
								<% checkWrite("wifiSecurity"); %> 
							</select><br><% checkWrite("PREFER_BAND_TIP_START"); %>（已开启双频合一功能）<% checkWrite("PREFER_BAND_TIP_END"); %>
						<!--	<select style="display:none" size="1" id="method" name="method" onChange="show_authentication()">
								<% checkWrite("wpaEncrypt"); %>
							</select> -->
						</td>
				</table>
			</td>
		</tr>
		<tr id="show_wep_auth" style="display:none">
			<td>
				<table width="400" border="0" cellpadding="4" cellspacing="0">
					<tr>
						<td width="45%">WEP 认证:</td> 
						<td colspan="2">
							<select style="width: 180px" size="1" name="auth_type">
							<% checkWrite("wlauth_type"); %>
						</td>
					</tr>
				</table>
			</td>
		</tr>
		<tr id="setting_wep" style="display:none">
			<td colspan="2" width="100%">
				<table width="400"  border="0" cellspacing="0" cellpadding="4" >		
					<input type="hidden" name="wepEnabled" value="ON" checked>
					<tr >
						<td width="45%">加密长度:</td>
						<td colspan="2"><select style="width: 180px" size="1" name="length0" id="length" onChange="updateWepFormat(document.wlanSetup, 0); onChangeWepKey(document.wlanSetup);">
							<option value=1> 64-bit</option>
							<option value=2>128-bit</option>

						</select></td>
					</tr>
					<tr>
						<td width="45%">输入密钥型态:</td>
						<td colspan="2"><select style="width: 180px" size="1" id="format" name="format0" onChange="setDefaultKeyValue(document.wlanSetup, 0); onChangeWepKey(document.wlanSetup);">
							<option value="1">ASCII</option>
							<option value="2">Hex</option>
						</select></td>
					</tr>
					<tr>
						<td width="45%">当前密钥索引:</td>
						<td colspan="2"><select style="width: 180px" size="1" id="defaultKeyidx" name="defaultKeyidx"> 
							<option value="1">1</option>
							<option value="2">2</option>
							<option value="3">3</option>
							<option value="4">4</option>
						</select></td>
					</tr>
					<tr>
						<td width="45%">密钥 1:</td>
						<td colspan="2">
						<input size="10" style="WIDTH: 180px" type="text" id="key" name="key0" maxlength="26" size="26" value="">
						<input size="10" style="WIDTH: 180px;display:none" type="text" id="empty_key" maxlength="26" size="26" value=""></td>
					</tr>
					<tr>
						<td width="45%">密钥 2:</td>
						<td colspan="2">
						<input size="10" style="WIDTH: 180px" type="text" id="key_1" name="key1" maxlength="26" size="26" value="">
						<input size="10" style="WIDTH: 180px;display:none" type="text" id="empty_key_1" maxlength="26" size="26" value=""></td>
					</tr>
					<tr>
						<td width="45%">密钥 3:</td>
						<td colspan="2">
						<input size="10" style="WIDTH: 180px" type="text" id="key_2" name="key2" maxlength="26" size="26" value="">
						<input size="10" style="WIDTH: 180px;display:none" type="text" id="empty_key_2" maxlength="26" size="26" value=""></td>
					</tr>
					<tr>
						<td width="45%">密钥 4:</td>
						<td colspan="2">
						<input size="10" style="WIDTH: 180px" type="text" id="key_3" name="key3" maxlength="26" size="26" value="">
						<input size="10" style="WIDTH: 180px;display:none" type="text" id="empty_key_3" maxlength="26" size="26" value=""></td>
					</tr>
				</table>	
			</td>
		</tr>
		<tr id="setting_wpa" style="display:none">
			<td colspan="2" width="100%">
				<table width="500" border="0" cellpadding="4" cellspacing="0">				
					<input type="hidden" name="wpaAuth" value="psk" checked>
					<tr id="show_wpa_psk2" style="display:none">
						<td width="31%">WPA 预认证共享密钥:</td>
						<td width="55%" colspan="2">
						<input size="10" style="WIDTH: 180px;height:30px" type="password" name="pskValue" id="wpapsk" size="32" maxlength="64" value="">
						<input type="checkbox" id="showpasswd" name="showpasswd" onclick="showPassWord('wpa');"> 显示密码
						</td>
					</tr>
				</table>
				<table width="400" border="0" cellpadding="4" cellspacing="0">
					<tr id="show_wpa_cipher" style="display:none">
						<td width="45%">加密/认证配置(WPA):</td>
						<td colspan="2"><select style="width: 180px" size="1" name="ciphersuite" id="ciphersuite" onChange="wps_settings_check();">
							<option value=1>TKIP</option>
							<option value=2>AES</option>
							<option value=3>TKIP+AES</option>
						</select></td>
					</tr>				
				</table>
				<table width="400" border="0" cellpadding="4" cellspacing="0">
					<tr id="show_wpa2_cipher" style="display:none">
						<td width="45%">加密/认证配置(WPA2):</td>
						<td colspan="2"><select style="width: 180px" size="1" name="wpa2ciphersuite" id="wpa2ciphersuite" onChange="wps_settings_check();">
							<option value=1>TKIP</option>
							<option value=2>AES</option>
							<option value=3>TKIP+AES</option>
						</select></td>
					</tr>
				</table>
				<table width="400" border="0" cellpadding="4" cellspacing="0">
					<tr id="show_wpa3_cipher" style="display:none">
						<td width="45%">加密/认证配置:</td>
						<td colspan="2"><select style="width: 180px" size="1" name="wpa3ciphersuite" id="wpa3ciphersuite">
							<option value=1>TKIP</option>
							<option value=2>AES</option>
							<option value=3>TKIP+AES</option>
						</select></td>
					</tr>
				</table>
			</td>
		</tr>
		<tr id="setting_wapi" style="display:none">
			<td colspan="2" width="100%">
				<table width="400" border="0" cellpadding="4" cellspacing="0">
					<tr id="show_wapi_cipher" style="display:none">
						<td width="45%">加密/认证配置(WAPI):</td>
						<td colspan="2"><select style="width: 180px" size="1" name="wapiAuth" id="wapiAuth" onchange="wapiauthtypechange()">
							<option value=1>WAPI-Cert</option>
							<option value=2 selected="selected">WAPI-PSK</option>
						</select></td>
					</tr>				
				</table>
				<table width="400" border="0" cellpadding="4" cellspacing="0">
					<tr id="show_wapi_psk1" style="display:none">
						<td width="45%">PSK FORMAT(WAPI):</td>
						<td colspan="2"><select style="width: 180px" size="1" name="wapipskFormat" id="wapipskFormat">
							<option value=0>ASCII</option>
							<option value=1>HEX</option>
						</select></td>
					</tr>
				</table>
				<table width="500" border="0" cellpadding="4" cellspacing="0">				
					<tr id="show_wapi_psk2" style="display:none">
						<td width="31%">WAPI 共享密钥:</td>
						<td width="55%" colspan="2">
						<input size="10" style="WIDTH: 180px;height:30px" type="password" name="wapipskValue" id="wapipskValue" maxlength="27" value="">
						<input type="checkbox" id="showpasswd1" name="showpasswd1" onclick="showPassWord('wapi');"> 显示密码
						</td>
					</tr>
					<tr id="show_wapi_cert" style="display:none">
						<td width="31%">WAPI 证书认证:</td>
						<td width="55%" colspan="2">
						<input class="btnsaveup" type="button" id="getwapicert" name="getwapicert" value="获取证书" onclick="javascrtpt:window.location.href='/bd/wapicert.asp'">
						</td>
					</tr>
				</table>
			</td>
		</tr>
		<tr id="setting_wps">
			<td colspan="2" width="100%">
				<table width="400" border="0" cellpadding="4" cellspacing="0">
					<tr>
						<td width="45%">WPS 使能:</td>
						<td valign="middle" width="30" height="30">
							<input type='checkbox' id='disableWPS' name='disableWPS' value="ON" onchange="WPSCheck(document.wlanSetup);"></td>
					</tr>
					<tr id="show_wps_button" style="display:none">
						<td width="45%">WPS 模式:</td>
						<td colspan="2">
						<input class="btnsaveup" type="button" id="triggerPBC" name="triggerPBC" value="Start WPS" onClick="trigger_WPS_button(this);"></td>
					</tr>
					
				</table>
				<table width="500" border="0" cellpadding="4" cellspacing="0">
					<tr id="show_wps_pin" style="display:none">
						<td width="31%">WPS PIN:</td>
						<td width="55%" colspan="2">
						<input type="text" name="localPin" size="10" style="width: 180px" maxlength="10" onkeypress="return noenter(event)" value=<% getInfo("wscLoocalPin"); %>></td>
						<input class="btnsaveup" type="button" value="重新产生PIN" name="genPIN" onClick="return genPinClicked(document.wlanSetup)"></td>
					</tr>
				</table>
			</td>
		</tr>
	</table>
	<br><br>
	<input type='hidden' name="lst" >
	<input type="hidden" name="wlan_idx" value=<% checkWrite("wlan_idx"); %>>
	<input type="hidden" name="pskFormat">
	<script>
		<% initPage("wlwpa_mbssid"); %>
		<% checkWrite("wpsVer"); %>
		<% checkWrite("wpa3_disable_wps"); %>
		show_authentication();
		defPskLen = document.wlanSetup.pskValue.value.length;
		updateWepFormat(document.wlanSetup, 0);
		
		//if(document.wlanSetup.wlSsidIdx.selectedIndex == 0)
		//	SSIDSelected(0);   
		//else
		//	SSIDSelected(1);   //SSID2
		SSIDSelected(document.wlanSetup.wlSsidIdx.value);
	</script>
	<p>  	
	<div id=wlUserTip>
		<font color=red>提示:</font> <br>
				&nbsp;&nbsp;&nbsp;&nbsp;安全方式设置为 None 时，传输数据不会被加密。 <br>
				&nbsp;&nbsp;&nbsp;&nbsp;其他用户可以随意接入您的无线网络。容易引起安全问题。 <br>
				&nbsp;&nbsp;&nbsp;&nbsp;若没有特殊需要，建议不使用。 
	</div>
	<div id=wlbandSteeringTip>
				&nbsp;&nbsp;&nbsp;&nbsp;开启双频合一功能，WLAN2.4G 将与WLAN5G使用相同的SSID、加密方式和密码;近距离优先选择速率更快的5G频段,  远距离优先选择穿墙性能更好的2.4G频段。 <br>
	</div>
				<p></p>
		<td width=10>&nbsp;</td>
	</div>
	</DIV>
	<br><br>
			<input type="hidden" value="/net_wlan_basic_11n_cmcc.asp" name="submit-url">
			<input type="hidden" id="action" name="action" value="0">
			<input type="hidden" id="ssid_idx" name="ssid_idx" value="0">
			<input class="btnsaveup" type='button' onClick='on_submit(this)' value='确定'>
			<button class="btnsaveup2" type="reset" onclick="window.location.reload()" value="Cancel">取消</button>
			<input type="hidden" name="postSecurityFlag" value="">
	</form></table>
	
<script language=JavaScript type=text/javascript>
function encrypChange()
{  
	with ( get_by_id('security_method'))
	{
		var securmode = getSelectVal('security_method');
		
		switch(securmode)
		{
			case '0':
			{
				get_by_id("wlUserTip").innerHTML = "<font color=red>提示:</font>"
				+ "<br>"
				+ "&nbsp;&nbsp;&nbsp;&nbsp;安全方式设置为 None 时，传输数据不会被加密。"
				+ "<br>"
				+ "&nbsp;&nbsp;&nbsp;&nbsp;其他用户可以随意接入您的无线网络。容易引起安全问题。"
				+ "<br>"
				+ "&nbsp;&nbsp;&nbsp;&nbsp;若没有特殊需要，建议不使用。";
				break;
			}
			case '1':
			{
				get_by_id("wlUserTip").innerHTML = "<font color=red>提示:</font>"
				+ "<br>"
				+ "&nbsp;&nbsp;&nbsp;&nbsp;安全方式设置为 WEP 时，传输数据经过加密。"
				+ "<br>"
				+ "&nbsp;&nbsp;&nbsp;&nbsp;密钥可由用户设置为64bit或128bit。";
				break;
			}
			case '2':
			{
				get_by_id("wlUserTip").innerHTML = "<font color=red>提示:</font>"
				+ "<br>"
				+ "&nbsp;&nbsp;&nbsp;&nbsp;安全方式设置为 WPA-PSK 时，传输数据经过加密。"
				+ "<br>"
				+ "&nbsp;&nbsp;&nbsp;&nbsp;密钥可由用户设置为8位到63位。建议使用。";
				break;
			}
			case '4':
			{
				get_by_id("wlUserTip").innerHTML = "<font color=red>提示:</font>"
				+ "<br>"
				+ "&nbsp;&nbsp;&nbsp;&nbsp;安全方式设置为 WPA2 时，传输数据经过加密。"
				+ "<br>"
				+ "&nbsp;&nbsp;&nbsp;&nbsp;密钥可由用户设置为8位到63位。需要操作系统支持。";
				break;
			}
			case '6':
			{
				get_by_id("wlUserTip").innerHTML = "<font color=red>提示:</font>"
				+ "<br>"
				+ "&nbsp;&nbsp;&nbsp;&nbsp;安全方式设置为 WPA/WPA2 时，传输数据经过加密。"
				+ "<br>"
				+ "&nbsp;&nbsp;&nbsp;&nbsp;密钥可由用户设置为8位到63位。需要操作系统支持。";
				break;
			}
			case '16':
			{
				get_by_id("wlUserTip").innerHTML = "<font color=red>提示:</font>"
				+ "<br>"
				+ "&nbsp;&nbsp;&nbsp;&nbsp;安全方式设置为 WPA3 时，传输数据经过加密。"
				+ "<br>"
				+ "&nbsp;&nbsp;&nbsp;&nbsp;密钥可由用户设置为8位到63位。需要操作系统支持。";
				break;
			}
			case '20':
			{
				get_by_id("wlUserTip").innerHTML = "<font color=red>提示:</font>"
				+ "<br>"
				+ "&nbsp;&nbsp;&nbsp;&nbsp;安全方式设置为 WPA2/WPA3 时，传输数据经过加密。"
				+ "<br>"
				+ "&nbsp;&nbsp;&nbsp;&nbsp;密钥可由用户设置为8位到63位。需要操作系统支持。";
				break;
			}
			default:
				break;
		}
	}
}
	on_init();
	encrypChange();
</script>
</blockquote>
</body>
<%addHttpNoCache();%>
</html>

<script language=JavaScript type=text/javascript>
function WPSCheck(element) 
{
	
	if( _WPS_running[0] != 0 && !element.elements["disableWPS"].checked)	//WPS is running
	{
		alert("当前WPS处于工作状态，无法关闭WPS功能！请按STOP WPS按钮后，再尝试关闭WPS功能。");
		window.location.reload();
	}
	
	if(element.elements["disableWPS"].checked && getSelectVal('security_method') == 1)
	{
		alert("加密模式为WEP时，无法开启WPS功能！");
		element.disableWPS.checked = false;
		return;
	}

	if(element.elements["disableWPS"].checked)
	{
		get_by_id("show_wps_button").style.display = "";
		get_by_id("show_wps_pin").style.display = "";
		get_by_id("disableWPS").value = "ON";
	}
	else
	{
		get_by_id("show_wps_button").style.display = "none";
		get_by_id("show_wps_pin").style.display = "none";
		get_by_id("disableWPS").value = "OFF";
	}
	
	return;
}


function trigger_WPS_button(obj)
{
	if(_WPS_running[0] == 0)  //TO Start
	{
		alert("请在2分钟内启动WPS连接.");	
		get_by_id("action").value = 1;   // start PBC
	}
	else //To Stop
	{
		get_by_id("action").value = 2;   // stop PBC
	}
	//obj.isclick = 1;
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
	document.wlanSetup.submit();
}

</script>
