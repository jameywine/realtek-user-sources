<%@LANGUAGE="VBSCRIPT" CODEPAGE="65001"%>
<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<!--系统默认模板-->
<HTML>
<HEAD>
<TITLE>中国电信</TITLE>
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
<SCRIPT type="text/javascript" src="share.js" charset="gbk"></SCRIPT>
<SCRIPT language="javascript" type="text/javascript">

/********************************************************************
**          on document load
********************************************************************/
var cgi = new Object();

var connectEnabled=0, autoconf=0;
var is_sync_vxd = <% checkWrite("isSyncVxdToRoot"); %>;
var isCFG80211WAPISuppot = <% checkWrite("isCFG80211WAPISuppot"); %>;

function get_by_id(id)
{
	with( document) {
		return getElementById(id);
	}
}

function show_wpa_settings()
{
	var dF=document.forms[0];
	var allow_tkip=0;

	get_by_id("show_wpa_psk1").style.display = "none";
	get_by_id("show_wpa_psk2").style.display = "none";	
	get_by_id("show_8021x_eap").style.display = "none";
	
	if (dF.wpaAuth[1].checked)
	{
		get_by_id("show_wpa_psk1").style.display = "";
		get_by_id("show_wpa_psk2").style.display = "";		
	}
	//else{
	//	if (wlanMode != 1)
	//	get_by_id("show_8021x_eap").style.display = "";
	//}	
}

function show_wapi_settings()
{
    var dF=document.forms[0];
    
    get_by_id("show_wapi_psk1").style.display = "none";
    get_by_id("show_wapi_psk2").style.display = "none";
    get_by_id("show_8021x_wapi").style.display = "none";
	get_by_id("show_wapi_cipher").style.display = "none";
    
    if (dF.wapiAuth[1].checked){ //WAPI-PSK
        get_by_id("show_wapi_psk1").style.display = "";
        get_by_id("show_wapi_psk2").style.display = "";
		get_by_id("show_wapi_cipher").style.display = "";
    }
    else if(dF.wapiAuth[0].checked){ //WAPI-CERT
		/*
        if (wlanMode != 1)
        {
            	get_by_id("show_8021x_wapi").style.display = "";
			if(''=='true')
			{
				get_by_id("show_8021x_wapi_local_as").style.display = "";
			}
			else
			{
				get_by_id("show_8021x_wapi_local_as").style.display = "none";
				dF.uselocalAS.checked=false;
			}
        }
		if (dF.wapiASIP.value == "192.168.1.1")
		{
			dF.uselocalAS.checked=true;
		}
		*/
		/* no need select cert server for client mode */
		get_by_id("show_wapi_cipher").style.display = "";
    }
}

function show_authentication()
{	
	var security = get_by_id("security_method");
	var enable_1x = get_by_id("use1x");	
	var form1 = document.forms[0] ;

	//if (wlanMode==1 && security.value == 6) {	/* client and WIFI_SEC_WPA2_MIXED */
	//	alert("Not allowed for the Client mode.");
	//	security.value = oldMethod;
	//	return false;
	//}
	//oldMethod = security.value;
	get_by_id("show_wep_auth").style.display = "none";	
	get_by_id("setting_wep").style.display = "none";
	get_by_id("setting_wpa").style.display = "none";
	get_by_id("setting_wapi").style.display = "none";
	get_by_id("show_wpa_psk1").style.display = "none";
	get_by_id("show_wpa_psk2").style.display = "none";
	get_by_id("show_wpa_cipher").style.display = "none";
	get_by_id("show_wpa2_cipher").style.display = "none";
	get_by_id("enable_8021x").style.display = "none";
	get_by_id("show_8021x_eap").style.display = "none";
	get_by_id("show_1x_wep").style.display = "none";
	get_by_id("show_wapi_cipher").style.display = "none";
    get_by_id("show_wapi_psk1").style.display = "none";
    get_by_id("show_wapi_psk2").style.display = "none";
    get_by_id("show_8021x_wapi").style.display = "none";	

	disableTextField(form1.security_method);
	
	if (security.value == 1){	/* WIFI_SEC_WEP */
		get_by_id("show_wep_auth").style.display = "";
		//disableRadioGroup(form1.auth_type);
		get_by_id("setting_wep").style.display = "";
		//if (wlanMode == 1) 
		
		/*
		else {
			get_by_id("enable_8021x").style.display = "";
			if(enable_1x.checked){		
				get_by_id("show_8021x_eap").style.display = "";
				get_by_id("show_1x_wep").style.display = "";
				get_by_id("setting_wep").style.display = "none";
				form1.auth_type[2].checked = true;
				form1.auth_type[0].disabled = true;
				form1.auth_type[1].disabled = true;
				form1.auth_type[2].disabled = true;
			}else{		
				get_by_id("setting_wep").style.display = "";
			}
		}*/
	
	}else if (security.value == 2 || security.value == 4 || security.value == 6 || security.value == 16 || security.value == 20){	/* WIFI_SEC_WPA/WIFI_SEC_WPA2/WIFI_SEC_WPA2_MIXED/WIFI_SEC_WPA3/WIFI_SEC_WPA2_WPA3_MIXED */
		//form1.ciphersuite_t.disabled = false;
		//form1.wpa2ciphersuite_t.disabled = false;

		get_by_id("setting_wpa").style.display = "";
		disableRadioGroup(form1.wpaAuth);
		if (security.value == 2) {	/* WIFI_SEC_WPA */
			get_by_id("show_wpa_cipher").style.display = "";
			disableCheckBox(form1.ciphersuite_t);
			disableCheckBox(form1.ciphersuite_a);
			/*
			if ( form1.isNmode.value == 1 ) {
				//alert("Select wpa and is Nmode");
				form1.ciphersuite_t.disabled = true;
				form1.ciphersuite_t.checked = false;
				form1.wpa2ciphersuite_t.disabled = true;
				form1.wpa2ciphersuite_t.checked = false;
			}
			*/
		}
		if(security.value == 4) {	/* WIFI_SEC_WPA2 */
			get_by_id("show_wpa2_cipher").style.display = "";
			disableCheckBox(form1.wpa2ciphersuite_t);
			disableCheckBox(form1.wpa2ciphersuite_a);
			/*
			if(new_wifi_sec){
					form1.wpa2ciphersuite_t.disabled = true;
					form1.wpa2ciphersuite_t.checked = false;
					form1.wpa2ciphersuite_a.disabled = true;
					form1.wpa2ciphersuite_a.checked = true;
			}
			else{
				if ( form1.isNmode.value == 1 ) {
					//alert("Select wpa2 and is Nmode");
					form1.ciphersuite_t.disabled = true;
					form1.ciphersuite_t.checked = false;
					form1.wpa2ciphersuite_t.disabled = true;
					form1.wpa2ciphersuite_t.checked = false;
				}
			}
			*/
		}
		if(security.value == 6){	/* WIFI_SEC_WPA2_MIXED */
			get_by_id("show_wpa_cipher").style.display = "";
			get_by_id("show_wpa2_cipher").style.display = "";
			disableCheckBox(form1.ciphersuite_t);
			disableCheckBox(form1.ciphersuite_a);
			disableCheckBox(form1.wpa2ciphersuite_t);
			disableCheckBox(form1.wpa2ciphersuite_a);
			/*
			if(new_wifi_sec){
				form1.ciphersuite_t.disabled = true;
				form1.ciphersuite_t.checked = true;
				form1.ciphersuite_a.disabled = true;
				form1.ciphersuite_a.checked = false;
				form1.wpa2ciphersuite_t.disabled = true;
				form1.wpa2ciphersuite_t.checked = false;
				form1.wpa2ciphersuite_a.disabled = true;
				form1.wpa2ciphersuite_a.checked = true;
			}
			else{
				form1.ciphersuite_t.disabled = false;
				form1.wpa2ciphersuite_t.disabled = false;
			}
			*/
		}		
		if(security.value == 16){
			get_by_id("show_wpa2_cipher").style.display = "";
			disableCheckBox(form1.wpa2ciphersuite_t);
			disableCheckBox(form1.wpa2ciphersuite_a);
		}
		if(security.value == 20)
		{
			get_by_id("show_wpa2_cipher").style.display = "";
			disableCheckBox(form1.wpa2ciphersuite_t);
			disableCheckBox(form1.wpa2ciphersuite_a);
		}
		show_wpa_settings();
	}else if(security.value == 8 )	/* WIFI_SEC_WAPI */
	{
		get_by_id("setting_wapi").style.display = "";
		disableRadioGroup(form1.wapiAuth);
		disableCheckBox(form1.wapiciphersuite_s);
		disableCheckBox(form1.wapiciphersuite_g);
		show_wapi_settings();
	}

/*	
	if (security.value == 0) {	// WIFI_SEC_NONE 
		if (wlanMode != 1) {
			get_by_id("enable_8021x").style.display = "";
			if(enable_1x.checked){		
				get_by_id("show_8021x_eap").style.display = "";
			}
			else {
				get_by_id("show_8021x_eap").style.display = "none";			
			}
		}
	}
	*/
}
 
function saveClickSSID()
{		
	var dF=document.forms[0];
	
	//wizardHideDiv();
	//show_div(true, ("wlan_security_div"));	
	get_by_id("wlan_security_div").style.display="";
	get_by_id("top_div").style.display="none";

	if(document.getElementById("pocket_encrypt").value == "no"){
		get_by_id("security_method").value = 0;
		dF.wlan_encrypt.value = 0;
	}
	else if(document.getElementById("pocket_encrypt").value == "WEP"){
		get_by_id("security_method").value = 1;
		dF.wlan_encrypt.value = 1;
	}
	else if(document.getElementById("pocket_encrypt").value.indexOf("WAPI") != -1)
	{
		if(isCFG80211WAPISuppot)
		{
			get_by_id("security_method").value = 8;
			dF.wlan_encrypt.value = 8;
			if(document.getElementById("pocket_encrypt").value.indexOf("WAPI-PSK") != -1){
				dF.wapiAuth[0].checked = false;
				dF.wapiAuth[1].checked = true;
				dF.wapi_auth_type.value = 2;
			}else if(document.getElementById("pocket_encrypt").value.indexOf("WAPI-CERT") != -1){
				dF.wapiAuth[0].checked = true;
				dF.wapiAuth[1].checked = false;
				dF.wapi_auth_type.value = 1;
			}

			if(document.getElementById("pocket_wapi_sm4_gcm").value.indexOf("SMS4") != -1){
				dF.wapiciphersuite_s.checked=true;
				dF.wapiciphersuite_g.checked=false;
				dF.wapi_sm4_gcm.value = 4;
			}else if(document.getElementById("pocket_wapi_sm4_gcm").value.indexOf("GCM") != -1){
				dF.wapiciphersuite_s.checked=false;
				dF.wapiciphersuite_g.checked=true;
				dF.wapi_sm4_gcm.value = 5;
			}else{
				alert("错误: 不支持的 WAPI 密码套件");
			}
		}else{
			alert("Error: not support wapi.");
		}
	}
	else if(document.getElementById("pocket_encrypt").value.indexOf("WPA3") != -1)
	{
		if(<% checkWrite("isWPA3Support"); %>)
		{
			get_by_id("security_method").value = 16;
			dF.wlan_encrypt.value = 16;
			dF.wpaAuth[0].checked=false;
			dF.wpaAuth[1].checked=true;
			dF.wpa2ciphersuite_t.checked=false;
			dF.wpa2ciphersuite_a.checked=true;
			dF.wpa2_tkip_aes.value = 2;
		}
		else
			alert("Error: not supported wpa3.");
		if(document.getElementById("pocket_encrypt").value.indexOf("WPA2-PSK") != -1)
		{
			get_by_id("security_method").value = 20;
			dF.wlan_encrypt.value = 20;
			
			if(document.getElementById("pocket_wpa2_tkip_aes").value.indexOf("aes")!=-1){
				dF.wpa2ciphersuite_t.checked=false;
				dF.wpa2ciphersuite_a.checked=true;
				dF.wpa2_tkip_aes.value = 2;
				if(document.getElementById("pocket_wpa2_tkip_aes").value.indexOf("tkip")!=-1)
				{
					dF.wpa2ciphersuite_t.checked=true;
					dF.wpa2ciphersuite_a.checked=true;
					dF.wpa2_tkip_aes.value = 3;
				}
			}
			else if(document.getElementById("pocket_wpa2_tkip_aes").value.indexOf("tkip")!=-1){
				dF.wpa2ciphersuite_t.checked=true;
				dF.wpa2ciphersuite_a.checked=false;
				dF.wpa2_tkip_aes.value = 1;
			}
			else{
				alert("错误: 不支持 wpa2 密码套件");//Added for test
			}
		}
	}
	else if(document.getElementById("pocket_encrypt").value.indexOf("WPA2") != -1){
		get_by_id("security_method").value = 4;
		dF.wlan_encrypt.value = 4;

		//if((client_mode_support_1x==1)&&(document.getElementById("pocket_encrypt").value.indexOf("-1X") !=-1)){
		//	dF.wpaAuth<% getIndex("wlan_idx"); %>[0].checked=true;
		//	dF.wpaAuth<% getIndex("wlan_idx"); %>[1].checked=false;
		//}
		//else
		{
			dF.wpaAuth[0].checked=false;
			dF.wpaAuth[1].checked=true;
		}
		
		if(document.getElementById("pocket_wpa2_tkip_aes").value.indexOf("aes")!=-1){
			dF.wpa2ciphersuite_t.checked=false;
			dF.wpa2ciphersuite_a.checked=true;
			dF.wpa2_tkip_aes.value = 2;
			if(document.getElementById("pocket_wpa2_tkip_aes").value.indexOf("tkip")!=-1)
			{
				dF.wpa2ciphersuite_t.checked=true;
				dF.wpa2ciphersuite_a.checked=true;
				dF.wpa2_tkip_aes.value = 3;
			}
		}
		else if(document.getElementById("pocket_wpa2_tkip_aes").value.indexOf("tkip")!=-1){
			dF.wpa2ciphersuite_t.checked=true;
			dF.wpa2ciphersuite_a.checked=false;
			dF.wpa2_tkip_aes.value = 1;
		}
		else{
			alert("错误: 不支持 wpa2 密码套件");//Added for test
		}

		if(document.getElementById("pocket_encrypt").value.indexOf("WPA-PSK") != -1)
		{
			get_by_id("security_method").value = 6;
			dF.wlan_encrypt.value = 6;
			
			if(document.getElementById("pocket_wpa_tkip_aes").value.indexOf("aes")!=-1){
				dF.ciphersuite_t.checked=false;
				dF.ciphersuite_a.checked=true;
				dF.wpa_tkip_aes.value = 2;
				if(document.getElementById("pocket_wpa_tkip_aes").value.indexOf("tkip")!=-1)
				{
					dF.ciphersuite_t.checked=true;
					dF.ciphersuite_a.checked=true;
					dF.wpa_tkip_aes.value = 3;
				}
			}
			else if(document.getElementById("pocket_wpa_tkip_aes").value.indexOf("tkip")!=-1){
				dF.ciphersuite_t.checked=true;
				dF.ciphersuite_a.checked=false;
				dF.wpa_tkip_aes.value = 1;
			}
			else{
				alert("错误: 不支持 wpa 密码套件");//Added for test
			}
		}
	}
	else if(document.getElementById("pocket_encrypt").value.indexOf("WPA") != -1){
		get_by_id("security_method").value = 2;
		dF.wlan_encrypt.value = 2;
		//if((client_mode_support_1x==1)&&(document.getElementById("pocket_encrypt").value.indexOf("-1X") !=-1)){
		//	dF.wpaAuth[0].checked=true;
		//	dF.wpaAuth[1].checked=false;
		//}
		//else
		{
			dF.wpaAuth[0].checked=false;
			dF.wpaAuth[1].checked=true;
		}

		if(document.getElementById("pocket_wpa_tkip_aes").value.indexOf("aes")!=-1){
			dF.ciphersuite_t.checked=false;
			dF.ciphersuite_a.checked=true;
			dF.wpa_tkip_aes.value = 2;
			if(document.getElementById("pocket_wpa_tkip_aes").value.indexOf("tkip")!=-1)
			{
				dF.ciphersuite_t.checked=true;
				dF.ciphersuite_a.checked=true;
				dF.wpa_tkip_aes.value = 3;
			}
		}
		else if(document.getElementById("pocket_wpa_tkip_aes").value.indexOf("tkip")!=-1){
			dF.ciphersuite_t.checked=true;
			dF.ciphersuite_a.checked=false;
			dF.wpa_tkip_aes.value = 1;
		}
		else{
			alert("错误: 不支持 wpa 密码套件");//Added for test
		}
	}
	else{
		alert("错误: 不支持加密");//Added for test
	}

	show_authentication();
	enableButton(dF.connect);
}

/*
function enableConnect()
{ 
  if (autoconf == 0) {
  enableButton(document.formWlSiteSurvey.connect);
  connectEnabled=1;
}
}
*/

//called in fmwlan.c
function enableConnect(selId)
{
	if(document.getElementById("select"))
		document.getElementById("select").value = "sel"+selId;
				
//	if(document.getElementById("next"))
//		enableTextField(parent.document.getElementById("next"));
		
	if(document.getElementById("pocket_ssid"))		
  		document.getElementById("pocket_ssid").value = document.getElementById("selSSID_"+selId).value;
  
	//document.getElementById("pocket_channel").value = document.getElementById("selChannel_"+selId).value;
  	//alert("pocket_channel="+parent.document.getElementById("pocket_channel").value);  

	if(document.getElementById("pocketAP_ssid"))
		document.getElementById("pocketAP_ssid").value = document.getElementById("selSSID_"+selId).value;
	document.getElementById("pocket_encrypt").value = document.getElementById("selEncrypt_"+selId).value;

	if(document.getElementById("pocket_wpa_tkip_aes"))
		document.getElementById("pocket_wpa_tkip_aes").value = document.getElementById("wpa_tkip_aes_"+selId).value;

	if(document.getElementById("pocket_wpa2_tkip_aes"))	
		document.getElementById("pocket_wpa2_tkip_aes").value = document.getElementById("wpa2_tkip_aes_"+selId).value;
	if(isCFG80211WAPISuppot){
		if(document.getElementById("pocket_wapi_sm4_gcm"))
			document.getElementById("pocket_wapi_sm4_gcm").value = document.getElementById("wapi_sm4_gcm_"+selId).value;
	}

  	if(document.wizardPocketGW)
	{
	  if(document.getElementById("wpa_tkip_aes_"+selId).value == "aes/tkip")
	  	document.wizardPocketGW.elements["ciphersuite0"].value = "aes";
	  else if(document.getElementById("wpa_tkip_aes_"+selId).value == "tkip")
	  	document.wizardPocketGW.elements["ciphersuite0"].value = "tkip";
	  else if(document.getElementById("wpa_tkip_aes_"+selId).value == "aes")
	  	document.wizardPocketGW.elements["ciphersuite0"].value = "aes";
	  	
	  if(document.getElementById("wpa2_tkip_aes_"+selId).value == "aes/tkip")
	  	document.wizardPocketGW.elements["wpa2ciphersuite0"].value = "aes";
	  else if(document.getElementById("wpa2_tkip_aes_"+selId).value == "tkip")
	  	document.wizardPocketGW.elements["wpa2ciphersuite0"].value = "tkip";
	  else if(document.getElementById("wpa2_tkip_aes_"+selId).value == "aes")
	  	document.wizardPocketGW.elements["wpa2ciphersuite0"].value = "aes";
	}

  connectEnabled=1;
  enableButton(document.forms[0].next);
}

function connectClick(obj)
{
  if (connectEnabled==1){
  	obj.isclick = 1;
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
	return true;
  }
  else
  	return false;
}

function updateState()
{
  if (document.formWlSiteSurvey.wlanDisabled.value == 1) 
  {
	disableButton(document.formWlSiteSurvey.refresh);
	disableButton(document.formWlSiteSurvey.next);
	disableButton(document.formWlSiteSurvey.connect);
  }
}

function backClick()
{
	var dF=document.forms[0];
		
	get_by_id("wlan_security_div").style.display="none";
	get_by_id("top_div").style.display="";
	//disableButton(document.formWlSiteSurvey.connect);

	dF.ciphersuite_t.checked=false;
	dF.ciphersuite_a.checked=false;
	dF.wpa2ciphersuite_t.checked=false;
	dF.wpa2ciphersuite_a.checked=false;
}

function on_submit(obj)
{	
	obj.isclick = 1;
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
	return true;
}

function setDefaultKeyValue(form, wlan_id)
{
  if (form.elements["length"+wlan_id].selectedIndex == 0) {
	if ( form.elements["format"+wlan_id].selectedIndex == 0) {
		form.elements["key"+wlan_id].maxLength = 5;
		form.elements["key"+wlan_id].value = "*****";
	}
	else {
		form.elements["key"+wlan_id].maxLength = 10;
		form.elements["key"+wlan_id].value = "**********";
	}
  }
  else {
  	if ( form.elements["format"+wlan_id].selectedIndex == 0) {
		form.elements["key"+wlan_id].maxLength = 13;		
		form.elements["key"+wlan_id].value = "*************";		
	}
	else {
		form.elements["key"+wlan_id].maxLength = 26;
		form.elements["key"+wlan_id].value ="**************************";		
	}
  }
}
  
function updateWepFormat(form, wlan_id)
{
	if (form.elements["length" + wlan_id].selectedIndex == 0) {
		form.elements["format" + wlan_id].options[0].text = 'ASCII (5 characters)';
		form.elements["format" + wlan_id].options[1].text = 'Hex (10 characters)';
		form.wepKeyLen[0].checked = true;
	}
	else {
		form.elements["format" + wlan_id].options[0].text = 'ASCII (13 characters)';
		form.elements["format" + wlan_id].options[1].text = 'Hex (26 characters)';
		form.wepKeyLen[1].checked = true;
	}
	
	setDefaultKeyValue(form, wlan_id);
}
</script>
</head>

<body topmargin="0" leftmargin="0" marginwidth="0" marginheight="0" alink="#000000" link="#000000" vlink="#000000">
<blockquote>
	<DIV align="left" style="padding-left:20px; padding-top:10px">
	<form action=/boaform/formWlSiteSurvey method=POST name="formWlSiteSurvey">
		<input type=hidden name="wlanDisabled" value="0">
		<input type=hidden id="pocket_encrypt" name="pocket_encrypt" value="">
		<input type=hidden id="pocket_wpa_tkip_aes" name="pocket_wpa_tkip_aes" value="">
		<input type=hidden id="pocket_wpa2_tkip_aes" name="pocket_wpa2_tkip_aes" value="">
		<input type=hidden id="pocket_wapi_sm4_gcm" name="pocket_wapi_sm4_gcm" value="">
		<input type=hidden id="wlan_encrypt" name="wlan_encrypt" value="">
		<input type=hidden id="wpa_tkip_aes" name="wpa_tkip_aes" value="">
		<input type=hidden id="wpa2_tkip_aes" name="wpa2_tkip_aes" value="">
		<input type=hidden id="wapi_sm4_gcm" name="wapi_sm4_gcm" value="">
		<input type=hidden id="wapi_auth_type" name="wapi_auth_type" value="">
		<input type=hidden id="select" name="select" value="">	
		
		<b>中继上联</b><br>
		<br>
		<hr align="left" class="sep" size="1" width="90%">
		<div id="wlsurvey">			
			<span id = "top_div">				
				<div class="data_vertical data_common_notitle">
					<div class="data_common ">
					<table>
						<% wlSiteSurveyTbl(); %>
					</table>
					</div>
				</div>
				<br>
				<br>
				<div class="btn_ctl">
					<input type="submit" value="刷新" name="refresh" onClick="return on_submit(this)" class="link_bg">&nbsp;&nbsp;
					<input type="button" value="下一步" name="next" onClick="saveClickSSID()" class="link_bg">
				</div>
			</span>			
			<span id = "wlan_security_div" style="display:none"> 
			<div>
				<table>
					<script>
						if(is_sync_vxd==1)
						{
							document.write('<tr>');
							document.write('<td width=\"40%%\">同步到扫描AP SSID(可以修改)和加密设置: ');
							document.write('</td>');
							document.write('<td>');
							document.write('<input type="checkbox" id="sync_vxd" name="sync_vxd" value="2">');
							document.write('</td>');
							document.write('</tr>');			
						}
					</script>
					<tr width=\"100%%\">
						<td width=\"40%%\">加密:&nbsp;</td>
						<td width=\"60%%\">
							<select size="1" id="security_method" name="security_method" onChange="show_authentication()">
								<% checkWrite("wifiClientSecurity"); %> 
							</select>
						</td>
					</tr>   
				 
					<tr id="enable_8021x" style="display:none" width=\"100%%\">		
						<td width=\"40%%\">802.1x 授权:&nbsp;</td>
						<td width=\"60%%\">
							<input type="checkbox" id="use1x" name="use1x" value="ON" onClick="show_8021x_settings()">
						</td>
					</tr>
				    
					<tr id="show_wep_auth" style="display:none" width=\"100%%\">
						<td width=\"40%%\">授权:&nbsp;</td>
						<td width=\"60%%\">
							<input name="auth_type" type=radio value="open" checked>开放系统
							<input name="auth_type" type=radio value="shared">共享金钥
							<input name="auth_type" type=radio value="both">自动
						</td>
					</tr>	
				 </table>

				 <!--wep encrypt-->
				 <table id="setting_wep" style="display:none">
						<input type="hidden" name="wepEnabled" value="ON" checked>
						<tr width=\"100%%\">
							<td width=\"40%%\">金钥长度:&nbsp;</td>
							<td width=\"60%%\">
								<select size="1" name="length0" id="key_length" onChange="updateWepFormat(document.formWlSiteSurvey, 0)">	
									<option value=1> 64-bit</option>
									<option value=2>128-bit</option>
								</select>
							</td>
						</tr>
						<tr width=\"100%%\">
							<td width=\"40%%\">金钥格式:&nbsp;</td>
							<td width=\"60%%\">
								<select id="key_format" name="format0" onChange="setDefaultKeyValue(document.formWlSiteSurvey, 0)">
								<option value="1">ASCII</option>
								<option value="2">Hex</option>					
								</select>
							</td>
						</tr>
						<tr width=\"100%%\">
							<td width=\"40%%\">加密金钥:&nbsp;</td>
							<td width=\"60%%\">
								<input type="text" id="key" name="key0" maxlength="26" size="26" value="">
							</td>
						</tr> 			
				</table>  

				<!--wpa encrypt-->
				<table>				
					<tr id="setting_wpa" style="display:none" width=\"100%%\">
						<td width=\"40%%\">授权模式:</td>
						<td width=\"60%%\">
							<input name="wpaAuth" type="radio" value="eap" onClick="show_wpa_settings()">Enterprise (RADIUS)
							<input name="wpaAuth" type="radio" value="psk" onClick="show_wpa_settings()">Personal (Pre-Shared Key)
						</td>
					</tr>  

					<tr id="show_wpa_cipher" style="display:none" width=\"100%%\">
						<td width=\"40%%\">WPA 密码套件:</td>
						<td width=\"60%%\">
							<input type="checkbox" name="ciphersuite_t" value=1>TKIP&nbsp;
							<input type="checkbox" name="ciphersuite_a" value=1>AES
						</td>
					</tr> 

					<tr id="show_wpa2_cipher" style="display:none" width=\"100%%\">
						<td width=\"40%%\">WPA2 密码套件:</td>
						<td width=\"60%%\">
							<input type="checkbox" name="wpa2ciphersuite_t" value=1>TKIP&nbsp;
							<input type="checkbox" name="wpa2ciphersuite_a" value=1>AES
						</td>
					</tr> 

					<tr id="show_wpa_psk1" style="display:none" width=\"100%%\">				
						<td width=\"40%%\">预先共享金钥格式:</td>
						<td width=\"60%%\">
							<select id="psk_fmt" name="pskFormat" onChange="">
								<option value="0">Passphrase</option>
								<option value="1">HEX (64 characters)</option>
							</select>
						</td>
					</tr>
					
					<tr id="show_wpa_psk2" style="display:none" width=\"100%%\">
						<td width=\"40%%\">预先共享金钥:</td>
						<td width=\"60%%\">
							<input type="password" name="pskValue" id="wpapsk" size="32" maxlength="64" value="">
						</td>
					</tr>
					 
					<tr id="setting_wapi" style="display:none" width=\"100%%\">
						<td width=\"40%%\">授权模式:</td>
						<td width=\"60%%\">
							<input name="wapiAuth" type="radio" value="eap" onClick="show_wapi_settings()">Enterprise (AS Server)
							<input name="wapiAuth" type="radio" value="psk" onClick="show_wapi_settings()">Personal (Pre-Shared Key)
						</td>
					</tr>

					<tr id="show_wapi_cipher" style="display:none" width=\"100%%\">
						<td width=\"40%%\">WAPI 密码套件:</td>
						<td width=\"60%%\">
							<input type="checkbox" name="wapiciphersuite_s" value=1>SMS4&nbsp;
							<input type="checkbox" name="wapiciphersuite_g" value=1>GCM-SM4
						</td>
					</tr>
					
					<tr id="show_wapi_psk1" style="display:none" width=\"100%%\">
						<td width=\"40%%\">预先共享金钥格式:</td>
						<td width=\"60%%\">
							<select id="wapi_psk_fmt" name="wapiPskFormat" onChange="">
								<option value="0">Passphrase</option>
								<option value="1">HEX (64 characters)</option>
							</select>
						</td>
					</tr>
					
					<tr id="show_wapi_psk2" style="display:none" width=\"100%%\">
						<td width=\"40%%\">预先共享金钥:</td>
						<td width=\"60%%\">
							<input type="password" name="wapiPskValue" id="wapipsk" size="32" maxlength="64" value="">
						</td>
					</tr>

					<tr id="show_1x_wep" style="display:none" width=\"100%%\">
						<td width=\"40%%\">金钥长度:</td>
						<td width=\"60%%\">
							<input name="wepKeyLen" type="radio" value="wep64">64 Bits
							<input name="wepKeyLen" type="radio" value="wep128">128 Bits
						</td>
					</tr>
				</table>
				<table id="show_8021x_eap" style="display:none">
						<tr width=\"100%%\">
							<td width=\"40%%\">RADIUS 伺服器 IP地址:</td>
							<td width=\"60%%\">
								<input id="radius_ip" name="radiusIP" size="16" maxlength="15" value="0.0.0.0"></td>
						</tr>
						<tr width=\"100%%\">
							<td width=\"40%%\">RADIUS 伺服器 物理局域端网口:</td>
							<td width=\"60%%\">
								<input type="text" id="radius_port" name="radiusPort" size="5" maxlength="5" value="1812"></td>
						</tr>
						<tr width=\"100%%\">
							<td width=\"40%%\">RADIUS 伺服器 密码:</td>
							<td width=\"60%%\"><input type="password" id="radius_pass" name="radiusPass" size="32" maxlength="64" value="12345"></td>
						</tr>
				</table>		
				<table id="show_8021x_wapi" style="display:none">
						<tr id="show_8021x_wapi_local_as" style="" width=\"100%%\">
							<td width=\"40%%\">使用本地端 AS 主机:</td>
							<td width=\"60%%\">
								<input type="checkbox" id="uselocalAS" name="uselocalAS" value="ON" onClick="show_wapi_ASip()">
							</td>
						</tr>
						<tr id="show_8021x_wapi_as" style="" width=\"100%%\">
							<td width=\"40%%\">AS 伺服器 IP地址:</td>
							<td width=\"60%%\">
								<input type="checkbox" id="wapiAS_ip" name="wapiASIP" size="16" maxlength="15" value="0.0.0.0">
							</td>
						</tr>        
				</table>
			</div>			
			<div class="btn_ctl">	
				<br>
				<input class="link_bg" type="button" value="返回" name="back" onClick="return backClick()">&nbsp;&nbsp;
				<input class="link_bg" type="submit" value="连接" name="connect" onClick="return connectClick(this)">
				<input type="hidden" value="/net_wlan_survey.asp" name="submit-url">				
				<input type="hidden" name="postSecurityFlag" value="">
			</div>			
			</span>			
		</div>
		<br>
		<hr align="left" class="sep" size="1" width="90%">
		<br>	
		
		<script>
		<% initPage("wlsurvey"); %>
		disableButton(document.formWlSiteSurvey.next);
		updateState(); 
		</script>
	</form>
	</div>
</blockquote>
</body>
<%addHttpNoCache();%>
</html>
