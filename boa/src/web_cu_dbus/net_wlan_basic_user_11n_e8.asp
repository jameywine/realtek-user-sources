<%@LANGUAGE="VBSCRIPT" CODEPAGE="65001"%>
<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<!--系统默认模板-->
<HTML>
<HEAD>
<TITLE>中国联通-WLAN配置</TITLE>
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
<script type="text/javascript" src="base64_code.js"></script>
<script type="text/javascript" src="share.js" charset="gbk"></script>
<SCRIPT language="javascript" type="text/javascript">

var cgi_wlBssid = "wlBssid"; // wlBssid值
var enbl = true; // 取wlEnbl值；true 表示启用无线, false 则不启用。
var ssid = "ChinaNet-one"; // SSID值
//var hiddenSSID = true; // 取消广播的开关, false 表示启用广播，true 表示不启用广播
var wlanMode = 1; // WLAN模式
var defaultBand = <% checkWrite("band"); %>;
var ssid_idx_now = 0;  //SSID1
var _Band2G5GSupport = new Array();
var regDomain; //, defaultChan;
var _wlanEnabled = new Array();
//var _band = new Array();
var _ssid = new Array();
var _bssid = new Array();
//var _chan = new Array();
//var _chanwid = new Array();
//var _ctlband = new Array();
//var _txRate = new Array();
//var _txpower = new Array();
//var _txpower_high = new Array();
var _hiddenSSID = new Array();
//var _wlCurrentChannel = new Array();
//var _auto = new Array();
//var _rf_used = new Array();
//var _shortGI0 = new Array();
//var _defaultKeyidx = new Array();  
var wlan_num = <% checkWrite("wlan_num"); %>;
//var wlan_support_8812e = <% checkWrite("wlan_support_8812e"); %>;
//var dfs_enable=<% checkWrite("dfs_enable"); %>;
var wlan_sta_control = 0;
var wlan_sta_control_enable = 0;
var wlan_module_enable = <% checkWrite("wlan_module_enable"); %>;
var wlan_rate_prior_enable = <% checkWrite("wlan_rate_prior_enable"); %>;
//var wlan_txpower_high_enable = <% checkWrite("wlan_txpower_high_enable"); %>;
var _wlan_rate_prior = new Array();


/*Auth*/
var ssidIdx = <% checkWrite("wlan_idx"); %>;//SSID索引号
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

/*WPS*/
var _WPS_running = new Array(); //running 
var wscDisable=new Array();

var ssidChinanet = "<% checkWrite("ssidLimit"); %>";

<% init_wlan_page(); %>
/********************************************************************
**          on document load
********************************************************************/
/*Auth*/
function changefield(){
	document.getElementById('wpapsk').type = 'password';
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
	}
	else if(security.value == 16 || security.value == 20) /*WIFI_SEC_WPA3/WIFI_SEC_WPA2_WPA3_MIXED*/
	{
		get_by_id("setting_wpa").style.display = "";
		get_by_id("show_wpa2_cipher").style.display = "";

		if (security.value == 16) {	/* WIFI_SEC_WPA3 */
			/*if(encrypt_value != security.value){
				form1.ciphersuite.value = 1;
			}
			else{*/
				if(cipher_value == 1)
					form1.ciphersuite.value = 2;
				if(cipher_value == 2)
					form1.ciphersuite.value = 2;
				if(cipher_value == 3)
					form1.ciphersuite.value = 2;
			//}
		}
		if (security.value == 20) {	/* WIFI_SEC_WPA2_WPA3_MIXED */
			/*if(encrypt_value != security.value){
				form1.ciphersuite.value = 1;
			}
			else{*/
				if(cipher_value == 1)
					form1.ciphersuite.value = 2;
				if(cipher_value == 2)
					form1.ciphersuite.value = 2;
				if(cipher_value == 3)
					form1.ciphersuite.value = 2;
			//}
		}
	show_wpa_settings();
	}
}

function setDefaultKeyValue(form, wlan_id)
{
	if (form.elements["length"+wlan_id].selectedIndex == 0) {
		if (form.elements["format"+wlan_id].selectedIndex == 0) {
			form.elements["key"].maxLength = 5;
			form.elements["key"].value = "*****";
			//form.elements["key_1"].maxLength = 5;
			//form.elements["key_2"].maxLength = 5;
			//form.elements["key_3"].maxLength = 5;
		}
		else {
			form.elements["key"].maxLength = 10;
			form.elements["key"].value = "**********";
			//form.elements["key_1"].maxLength = 10;
			//form.elements["key_2"].maxLength = 10;
			//form.elements["key_3"].maxLength = 10;
		}
	}
	else {
		if (form.elements["format"+wlan_id].selectedIndex == 0) {
			form.elements["key"].maxLength = 13;		
			form.elements["key"].value = "*************";
			//form.elements["key_1"].maxLength = 13;	
			//form.elements["key_2"].maxLength = 13;	
			//form.elements["key_3"].maxLength = 13;	
		}
		else {
			form.elements["key"].maxLength = 26;
			form.elements["key"].value ="**************************";
			//form.elements["key_1"].maxLength = 26;
			//form.elements["key_2"].maxLength = 26;
			//form.elements["key_3"].maxLength = 26;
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
	if (form.key0.value.length != keyLen) {
		alert('不合法的key length值, 应为' + keyLen + '字元');
		form.key0.focus();
		return 0;
	}
	/*
	if (form.key1.value.length != keyLen) {
		alert('不合法的key length值, 应为' + keyLen + '字元');
		form.key1.focus();
		return 0;
	}
	if (form.key2.value.length != keyLen) {
		alert('不合法的key length值, 应为' + keyLen + '字元');
		form.key2.focus();
		return 0;
	}
	if (form.key3.value.length != keyLen) {
		alert('不合法的key length值, 应为' + keyLen + '字元');
		form.key3.focus();
		return 0;
	}
	*/
	if (form.key0.value == "*****" ||
		form.key0.value == "**********" ||
		form.key0.value == "*************" ||
		form.key0.value == "**************************" )
		return 1;

	if (form.format0.selectedIndex==0)
		return 1;

	for (var i=0; i<form.key0.value.length; i++) {
		if ( (form.key0.value.charAt(i) >= '0' && form.key0.value.charAt(i) <= '9') ||
			(form.key0.value.charAt(i) >= 'a' && form.key0.value.charAt(i) <= 'f') ||
			(form.key0.value.charAt(i) >= 'A' && form.key0.value.charAt(i) <= 'F') )
			continue;

		alert("不合法的key值, 应为十六进制 (0-9 or a-f).");
		form.key0.focus();
		return 0;
	}
	/*
	for (var i=0; i<form.key1.value.length; i++) {
		if ( (form.key1.value.charAt(i) >= '0' && form.key1.value.charAt(i) <= '9') ||
			(form.key1.value.charAt(i) >= 'a' && form.key1.value.charAt(i) <= 'f') ||
			(form.key1.value.charAt(i) >= 'A' && form.key1.value.charAt(i) <= 'F') )
			continue;

		alert("不合法的key值, 应为十六进制 (0-9 or a-f).");
		form.key1.focus();
		return 0;
	}
	for (var i=0; i<form.key2.value.length; i++) {
		if ( (form.key2.value.charAt(i) >= '0' && form.key2.value.charAt(i) <= '9') ||
			(form.key2.value.charAt(i) >= 'a' && form.key2.value.charAt(i) <= 'f') ||
			(form.key2.value.charAt(i) >= 'A' && form.key2.value.charAt(i) <= 'F') )
			continue;

		alert("不合法的key值, 应为十六进制 (0-9 or a-f).");
		form.key2.focus();
		return 0;
	}
	for (var i=0; i<form.key3.value.length; i++) {
		if ( (form.key3.value.charAt(i) >= '0' && form.key3.value.charAt(i) <= '9') ||
			(form.key3.value.charAt(i) >= 'a' && form.key3.value.charAt(i) <= 'f') ||
			(form.key3.value.charAt(i) >= 'A' && form.key3.value.charAt(i) <= 'F') )
			continue;

		alert("不合法的key值, 应为十六进制 (0-9 or a-f).");
		form.key3.focus();
		return 0;
	}*/
	
	return 1;
}

function postSecurity(encrypt, enable1X, wpaAuth, wpaPSKFormat, wpaPSK, rsPort, rsIpAddr, rsPassword, uCipher, wpa2uCipher, wepAuth, wepLen, wepKeyFormat) 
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
		_wepLen[index], _wepKeyFormat[index]);
/*	document.wlanSetup.wpaSSID.length = 0;

	if(ssidIdx==0)
	{
		document.wlanSetup.wpaSSID.options[0] = new Option("SSID1", "0", false, false);
		document.wlanSetup.wpaSSID.options[1] = new Option("SSID2", "1", false, false);
		document.wlanSetup.wpaSSID.length = 2;
	}
	else
	{
		document.wlanSetup.wpaSSID.options[0] = new Option("SSID5", "0", false, false);
		document.wlanSetup.wpaSSID.length = 1;
	}
*/
}

/*End of Auth*/

function on_init()
{
	changefield();
	with (document.wlanSetup) {

		wlanEnabled.checked = wlan_module_enable;
		//txpower.selectedIndex = _txpower[ssid_idx_now];
		hiddenSSID.checked = _hiddenSSID[ssid_idx_now];
		//elements.wlan_idx.value = 0;
		//chanwid.selectedIndex = _chanwid[ssid_idx_now];
		//shortGI0.selectedIndex = _shortGI0[ssid_idx_now];
		wlSecCbClick(wlanEnabled);
	}

	with (document.wlanSetup) {
		//defaultKeyidx.selectedIndex = _defaultKeyidx[ssid_idx_now];
		//disableWPS.checked = !wscDisable[ssid_idx_now];
	}
/*		
	if(document.wlanSetup.elements["disableWPS"].checked)
	{
		get_by_id("show_wps_button").style.display = "";
		get_by_id("disableWPS").value = "ON";
	}
	else
	{
		get_by_id("show_wps_button").style.display = "none";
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
*/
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

/********************************************************************
**          on document submit
********************************************************************/
function on_submit() 
{
	var str, num;


	if (document.wlanSetup.wlanEnabled.checked) {
		str = document.wlanSetup.ssid.value;

		if (str.length == 0) {
			alert("SSID不能为空.");
			return;
		}

		if(ssidChinanet == 1){
			if (str.indexOf("ChinaNet-") != 0) {
				alert('SSID "' + str + '" 不是以ChinaNet-开头，请重新输入。');
				return;
			}
		}
		
		if (byteLength(str)>32) {
			alert('SSID "' + str + '" 不能大于32个字符。');
			return;
		}

		//if (isIncludeInvalidChar(str)) {
		//	alert("SSID 含有非法字符，请重新输入!");
		//	return;
		//}
		/*
		if ( validateNum(document.wlanSetup.beaconInterval.value) == 0 ) {
			document.wlanSetup.beaconInterval.focus();
			return;
		}
		num = parseInt(document.wlanSetup.beaconInterval.value);
		if (document.wlanSetup.beaconInterval.value=="" || num < 20 || num > 1024) {
			alert("Beacon信标帧发送间隔应介于20~1024之间");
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
		*/

		
		form = document.wlanSetup;
		if (form.security_method.value == 0) {	/* WIFI_SEC_NONE */
			alert("警告: 未设定加密! 网路可能不安全!"); //Warning : security is not set!this may be dangerous!
		}
		
		if (form.security_method.value == 1) {	/* WIFI_SEC_WEP */
			if (check_wepkey() == false)
				return false;
			//document.wlanSetup.disableWPS.checked = false;
			
			//if(document.wlanSetup.wlSsidIdx.selectedIndex == 0)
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
				
				//if(document.wlanSetup.wlSsidIdx.selectedIndex == 0)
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
						
//						if(document.wlanSetup.wlSsidIdx.selectedIndex == 0)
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
//						if(document.wlanSetup.wlSsidIdx.selectedIndex == 0)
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
				form.pskValue.value= encode64(form.pskValue.value);
			}
		}
		else if(form.security_method.value == 16 || form.security_method.value == 20)
		{
			if (form.security_method.value == 16) {	/* WIFI_SEC_WPA3 */
				alert("Warning: only aes works for WPA3! ");
			
				/*if (form.ciphersuite.value == 3) 
				{
					alert("不能同时选择TKIP and AES"); //Can't select TKIP and AES in the same time.
					return false;
				}*/
				//document.wlanSetup.disableWPS.checked = false;
				
				//if(document.wlanSetup.wlSsidIdx.selectedIndex == 0)
					//alert("通知: 当使用WPA only时, WPS会被关闭!"); //Info : WPS will be disabled when using WPA only!
			}
			if (form.security_method.value == 20) {	/* WIFI_SEC_WPA2_WPA3_MIXED */
		
				/*if (wlanMode == 1 && ((form.ciphersuite.value == 3) || (form.wpa2ciphersuite.value == 3))) 
				{
					alert("在client模式, 不能同时选择TKIP and AES"); //In the Client mode, you can't select TKIP and AES in the same time.
					return false;				
				}*/

				/*if (wps20 && form.ciphersuite.value == 1 && form.wpa2ciphersuite.value == 1)			
				{
//						if(document.wlanSetup.wlSsidIdx.selectedIndex == 0)
							alert("通知: 当使用TKIP only时, WPS会被关闭!"); //Info : WPS will be disabled when using TKIP only!
							
						//document.wlanSetup.disableWPS.checked = false;
				}*/
				alert("Warning: only aes works for WPA2 WPA3 Mixed! ");
			}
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
				form.pskValue.value= encode64(form.pskValue.value);
			}
		}
	}

	postTableEncrypt(document.forms[0].postSecurityFlag, document.wlanSetup);
	
	document.wlanSetup.submit();
}

function wlStaControlCbClick(cb)
{
	var status = cb.checked;
	var idx = ssid_idx_now;

	if(status==1 && idx==0 && _Band2G5GSupport[idx]==2){
		document.wlanSetup.ssid.disabled = true;
		document.getElementById("adminWlSec").style.display = "none";
	}
	else{
		document.wlanSetup.ssid.disabled = false;
		document.getElementById("adminWlSec").style.display = "";
	}

}

function enableSSIDCbClick(cb)
{
	var status = cb.checked;
	var idx = ssid_idx_now;

	if( _Band2G5GSupport[0]==1 && idx==0){
		document.getElementById("wlStaControl").style.display = status? "":"none";
	}
}
function BandSelected(index)
{
	var chan_selIdx = 0;
	
	//document.wlanSetup.band.value = _band[index];
	//document.wlanSetup.elements["wlan_idx"].value = 0;
	/*
	document.wlanSetup.wlSsidIdx.length = 0;
	if(index==0 || index==2)
	{
		document.wlanSetup.wlSsidIdx.options[0] = new Option("SSID1", "0", false, false);
		document.wlanSetup.wlSsidIdx.options[1] = new Option("SSID2", "1", false, false);
		document.wlanSetup.wlSsidIdx.length = 2;
		document.wlanSetup.wlSsidIdx.selectedIndex = 0;
		if(index==2)
			document.wlanSetup.wlSsidIdx.selectedIndex = 1;
	}
	else
	{
		document.wlanSetup.wlSsidIdx.options[0] = new Option("SSID5", "0", false, false);
		document.wlanSetup.wlSsidIdx.length = 1;
	}*/
	
	if(wlan_sta_control==1 && index==0 && _Band2G5GSupport[index]==2){
		document.wlanSetup.ssid.disabled = true;
		document.getElementById("adminWlSec").style.display = "none";
	}
	else{
		document.wlanSetup.ssid.disabled = false;
		document.getElementById("adminWlSec").style.display = "";
	}
	document.wlanSetup.ssid.value = _ssid[index];
	//document.getElementById('cur_wlChannel').innerHTML = '当前信道: '+ _wlCurrentChannel[index];
	document.wlanSetup.hiddenSSID.checked = _hiddenSSID[index];
	//document.wlanSetup.chanwid.selectedIndex = _chanwid[index];
	//document.wlanSetup.ctlband.selectedIndex = _ctlband[index];
	//document.wlanSetup.shortGI0.selectedIndex = _shortGI0[index];
	//document.wlanSetup.defaultKeyidx.selectedIndex = _defaultKeyidx[index];
			
	//if(document.wlanSetup.elements.namedItem("dot11kEnabled")!= null)	
	//	document.wlanSetup.dot11kEnabled[_wlan_11k[index]==0?1:0].checked = true;
	//if(document.wlanSetup.elements.namedItem("dot11vEnabled")!= null){
	//	document.wlanSetup.dot11vEnabled[_wlan_11v[index]==0?1:0].checked = true;
	//	document.getElementById("dot11v").style.display = _wlan_11k[index]? "" : "none";
	//}
	document.wlanSetup.enableSSID.checked = _wlanEnabled[index]? true: false;
	
	//txrate = _txRate[index];
	//auto = _auto[index];
	//updateBand(index, _band[0], _band[index]);
	//get_rate(txrate);
	//updatePage(false);

	//showtxpower_updated(_band[index], _txpower[index], _txpower_high[index]);

	/*var status = _wlanEnabled[index];*/
	var status = 1;  
	//var band_value = parseInt(document.wlanSetup.band.value, 10) + 1;

	with (document.wlanSetup) {
		//wlSecInfo.style.display = status ? "block" : "none";
		//if(index == 0)
		//	optionfor11n.style.display = (status && (band_value >= 8)) ? "block" : "none";
		//else
		//	optionfor11n.style.display = "none";
		//ShortGI.style.display = (status && (band_value >= 8)) ? "" : "none";
		//SpeedID.style.display = (status && ((band_value == 8)||(band_value == 11))) ? "" : "none";
		//SpeedIDup.style.display = (status && (band <= 3)) ? "" : "none";
		adminWlinfo.style.display = status ? "block" : "none";
		//if(index == 0)
		//	adminWlinfo_1.style.display = status ? "block" : "none";
		//else
		//	adminWlinfo_1.style.display = "none";

		//if(index == 0)
		//	wlRatePrior.style.display = wlan_rate_prior_enable ? "block" : "none";
		//else
		//	wlRatePrior.style.display = "none";
		if(wlan_rate_prior_enable == 1)
			wlanRatePrior.checked = _wlan_rate_prior[index];
		/*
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
		*/
		/*
		wlBand.style.display = user_mode ? "" : "none";
		if(index == 0)
			ShortGI.style.display = user_mode ? "" : "none";
		else
			ShortGI.style.display = "none";
		*/
		//if(wlan_sta_control_enable==1 && index==0 && _Band2G5GSupport[index]==1)
		//	wlStaControl.style.display = "";
		//else
		//	wlStaControl.style.display = "none";

		if(wlan_sta_control==1 && index==0)
			wlStaControl_dsc.style.display = "";
		else
			wlStaControl_dsc.style.display = "none";
			
		//beaconInterval.value = _wlan_beacon_interval[index];
		//dtimPeriod.value = _wlan_dtim_period[index];
/*		
		if(band.selectedIndex!=0 && band.selectedIndex!=2 )
			chan.selectedIndex = _chan[index];
		else
		{
			for (chan_selIdx=0; chan_selIdx<10; chan_selIdx++) {
				if(chan.options[chan_selIdx].value == _chan[index])
				{
					chan.selectedIndex = chan_selIdx;
					break;
				}
			}
		}
*/
  	}
}

function update_ssid_info()
{
	with (document.wlanSetup) {

		ssid_idx_now = wlSsidIdx.value;
		get_by_id("ssid_idx").value = wlSsidIdx.value;	
		//window.location.reload();
		BandSelected(wlSsidIdx.value);
		SSIDSelected(wlSsidIdx.value);
/*
		if(wlSsidIdx.selectedIndex == 0)	 //SSID1
		{
			ssid_idx_now = 0;
			get_by_id("ssid_idx").value = 0;	
			window.location.reload();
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
		}
*/
	}
}

function showPassWord()
{
	var passwordtx = document.getElementById('wpapsktx'),  password = document.getElementById('wpapsk');
	passwordtx.value = password.value;
	password.style.display = 'none';
	passwordtx.style.display = 'inline';
	password.focus();
}

function hidePassWord()
{
	var passwordtx = document.getElementById('wpapsktx'),  password = document.getElementById('wpapsk');
	passwordtx.style.display = 'none';
	password.style.display = 'inline';
	password.focus();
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
	<div id='wlSecInfoDualband'>
	<table border="0" cellpadding="4" cellspacing="0" width="400">
		<tr id="wlStaControl" style="display:none"><td valign="middle" align="center" width="30" height="30">
		<input type='checkbox' name='wlanStaControl' onClick='wlStaControlCbClick(this);' value="ON"></td>
		<td>启用双频设定为相同的SSID (此功能启用时双频使用2.4G SSID及加密模式)</td></tr>
		<tr id="wlStaControl_dsc" style="display:none">
		<td colspan="2">已启用双频设定为相同的SSID (双频使用2.4G SSID及加密模式)</td>
		</tr>
		</table>
	<script>//BandSelected(0);</script>
	</div>
	<table border="0" cellpadding="4" cellspacing="0"  width="400">
		<tr id="wlRatePrior" style="display:none">
			<td valign="middle" align="center" width="30" height="30">
				<input type='checkbox' name='wlanRatePrior' onClick='wlRatePriorCbClick(this);' value="ON"></td>
			<td>启用速率优先</td>
		</tr>
	</table>
	<table border="0" cellpadding="4" cellspacing="0" width=400>
		<tr style="display:none">
			<td width="45%">SSID 索引:</td>
			<td colspan="2"><select style="width: 180px" name="wlSsidIdx" onchange="update_ssid_info(); encrypChange();">
				<% checkWrite("wlshowSSIDidx"); %>
			</select></td>
		</tr>
		<tr>
			<td width="45%">SSID名称:</td>
			<td colspan="2">
			<input type="text" size="10" style="WIDTH: 180px" name='ssid' maxlength="32" value=""></td>
		</tr>
	</table>
	<div id="adminWlinfo"  style="display:none">
	<table border="0" cellpadding="4" cellspacing="0" width="400">		
		<tr style="display:none">
			<td width="45%">SSID使能:</td>
			<td valign="middle" width="30" height="30">
				<input type='checkbox' name='enableSSID' onClick='enableSSIDCbClick(this);' value="ON"></td>
		</tr>
		<tr>
			<td width="45%">广播取消:</td>
			<td valign="middle" width="30" height="30">
				<input type='checkbox' name='hiddenSSID' value="ON"></td>
		</tr>
	</table>          
	</div> 	
			<!--<input type="hidden" name="wlan_idx" value=0>-->
		<script>
				<% initPage("wle8basic"); %>
		</script>
	<div id="adminWlSec">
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
						<td colspan="2"><select style="width: 180px" size="1" id="security_method" name="security_method" onChange="show_authentication(), encrypChange()">
								<% checkWrite("wifiSecurity"); %> 
							</select>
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
						<td colspan="2"><select style="width: 180px" size="1" name="length0" id="length0" onChange="updateWepFormat(document.wlanSetup, 0)">
							<option value=1> 64-bit</option>
							<option value=2>128-bit</option>

						</select></td>
					</tr>
					<tr>
						<td width="45%">输入密钥型态:</td>
						<td colspan="2"><select style="width: 180px" size="1" id="format0" name="format0" onChange="setDefaultKeyValue(document.wlanSetup, 0)">
							<option value="1">ASCII</option>
							<option value="2">Hex</option>
						</select></td>
					</tr>
					<!--<tr>
						<td width="45%">当前密钥索引:</td>
						<td colspan="2"><select style="width: 180px" size="1" id="defaultKeyidx" name="defaultKeyidx"> 
							<option value="1">1</option>
							<option value="2">2</option>
							<option value="3">3</option>
							<option value="4">4</option>
						</select></td>
					</tr>-->
					<tr>
						<td width="45%">密钥 </td>
						<td colspan="2">
						<input size="10" style="WIDTH: 180px" type="text" id="key" name="key0" maxlength="26" size="26" value=""></td>
					</tr>
					<!--
					<script language=JavaScript type=text/javascript>
						form = document.wlanSetup;
						form.key0.value = "<% getInfo("wlanWEPKey1"); %>";
					</script>
					<tr>
						<td width="45%">密钥 1:</td>
						<td colspan="2">
						<input size="10" style="WIDTH: 180px" type="text" id="key" name="key0" maxlength="26" size="26" value=""></td>
					</tr>
					<tr>
						<td width="45%">密钥 2:</td>
						<td colspan="2">
						<input size="10" style="WIDTH: 180px" type="text" id="key_1" name="key1" maxlength="26" size="26" value=""></td>
					</tr>
					<tr>
						<td width="45%">密钥 3:</td>
						<td colspan="2">
						<input size="10" style="WIDTH: 180px" type="text" id="key_2" name="key2" maxlength="26" size="26" value=""></td>
					</tr>
					<tr>
						<td width="45%">密钥 4:</td>
						<td colspan="2">
						<input size="10" style="WIDTH: 180px" type="text" id="key_3" name="key3" maxlength="26" size="26" value=""></td>
					</tr>
					<script language=JavaScript type=text/javascript>
						form = document.wlanSetup;
						form.key0.value = "<% getInfo("wlanWEPKey1"); %>";
						form.key1.value = "<% getInfo("wlanWEPKey2"); %>";
						form.key2.value = "<% getInfo("wlanWEPKey3"); %>";
						form.key3.value = "<% getInfo("wlanWEPKey4"); %>";
					</script>
					-->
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
						<input size="10" style="WIDTH: 180px" type="text" onfocus="changefield();" name="pskValue" id="wpapsk" size="32" maxlength="64" value="">
						<input size="10" style="WIDTH: 180px;display: none;" type="text" name="pskValuetx" id="wpapsktx" size="32" maxlength="64" value="">
						<input class="btnsaveup" type="button" id="showpasswd" name="showpasswd" value="显示密码" onmousedown="showPassWord();" onmouseup="hidePassWord();">
						</td>
					</tr>
				</table>
				<table width="400" border="0" cellpadding="4" cellspacing="0">
					<tr id="show_wpa_cipher" style="display:none">
						<td width="45%">加密/认证配置(WPA):</td>
						<td colspan="2"><select style="width: 180px" size="1" name="ciphersuite" id="ciphersuite">
							<option value=1>TKIP</option>
							<option value=2>AES</option>
							<option value=3>TKIP+AES</option>
						</select></td>
					</tr>				
				</table>
				<table width="400" border="0" cellpadding="4" cellspacing="0">
					<tr id="show_wpa2_cipher" style="display:none">
						<td width="45%">加密/认证配置(WPA2):</td>
						<td colspan="2"><select style="width: 180px" size="1" name="wpa2ciphersuite" id="wpa2ciphersuite">
							<option value=1>TKIP</option>
							<option value=2>AES</option>
							<option value=3>TKIP+AES</option>
						</select></td>
					</tr>
				</table>
			</td>
		</tr>
		<!--<tr id="setting_wps">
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
						<input class="btnsaveup" type="button" id="triggerPBC" name="triggerPBC" value="Start WPS" onClick="trigger_WPS_button();">
					</tr>
				</table>
			</td>
		</tr>-->
	</table>
	</div>
	<br><br>
	<input type='hidden' name="lst" >
	<input type="hidden" name="wlan_idx" value=<% checkWrite("wlan_idx"); %>>
	<input type="hidden" name="pskFormat">
	<script>
		<% initPage("wlwpa_mbssid"); %>
		<% checkWrite("wpsVer"); %>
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
				<p></p>
		<td width=10>&nbsp;</td>
	</div>
	<br><br>
			<input type="hidden" value="/net_wlan_basic_user_11n_e8.asp" name="submit-url">
			<input type="hidden" id="action" name="action" value="0">
			<input type="hidden" id="ssid_idx" name="ssid_idx" value="0">
			<input class="btnsaveup" type='button' onClick='on_submit()' value='确定'>		
			<input type="button" class="btnsaveup2" value="取消" onclick="window.location.reload()">
	<input type="hidden" name="postSecurityFlag" value="">
	</form>
	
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
</DIV>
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
		get_by_id("disableWPS").value = "ON";
	}
	else
	{
		get_by_id("show_wps_button").style.display = "none";
		get_by_id("disableWPS").value = "OFF";
	}
	
	return;
}


function trigger_WPS_button()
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
	document.wlanSetup.submit();
}

</script>
