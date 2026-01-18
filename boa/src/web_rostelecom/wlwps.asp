<% SendWebHeadStr();%>
<title><% multilang(LANG_WI_FI_PROTECTED_SETUP); %></title>

<style>
.on {display:on}
.off {display:none}
</style>
<script>
var wps20;
var wps_version_configurable;
var isClient;
var isConfig;
var hidden_ssid=<% getInfo("hidden_ssid"); %>;
var wpa_cipher=<% getInfo("wpa_cipher"); %>;
var wpa2_cipher=<% getInfo("wpa2_cipher"); %>;
var encrypt=<% getInfo("encrypt"); %>;						
var enable1x=<% getInfo("enable1X"); %>;
var wpa_auth=<% getInfo("wpaAuth"); %>;
var mode=<% getInfo("wlanMode"); %>;
var is_adhoc=<% getInfo("networkType"); %>;
var autolockdown_stat=<% getInfo("lockdown_stat"); %>;
var wpsUseVersion=<% getInfo("wpsUseVersion"); %>;
var wpa3_disable_wps;
var warn_msg1='WPS was disabled automatically because wireless mode setting could not be supported. ' +
				'You need go to Wireless/Basic page to modify settings to enable WPS.';
var warn_msg2='WPS was disabled automatically because Radius Authentication could not be supported. ' +
				'You need go to Wireless/Security page to modify settings to enable WPS.';
var warn_msg3="PIN number was generated. You have to click \'Apply Changes\' button to make change effectively.";
var warn_msg4='WPS was disabled automatically because broadcast SSID is disabled. ' +
				'You need go to Wireless/Advanced Settings page to modify settings to enable WPS.';
var warn_msg5='WPS was disabled automatically because Encryption type could not be WEP. ' +
				'You need go to Wireless/Security page to modify settings to enable WPS.';
var warn_msg6='WPS was disabled automatically because WPA only or TKIP only is not supported. ' +
				'You need go to Wireless/Security page to modify settings to enable WPS.';
var warn_msg7='WPS was disabled automatically because WPA3 only is not supported. ' +
				'You need go to Wireless/Security page to modify settings to enable WPS.';
var disable_all=0;

function noenter(e)
{
	if (window.event)	//IE
		return !(e.keyCode == 13);
	else if (e.which)	//Netscape/Firefox/Opera
		return !(e.which == 13);
}

function triggerPBCClicked(obj)
{
	obj.isclick = 1;
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
  	return true;
}

// WPS2DOTX , for brute force attack unlock
function unlockdownClicked(obj)
{	
	obj.isclick = 1;
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
	return true;
}

function checkWPSstate(form)
{
	if (autolockdown_stat && !form.elements["disableWPS"].checked) {
		enableButton(form.elements["unlockautolockdown"]);		
	}else{
		disableButton(form.elements["unlockautolockdown"]);
	}  
	if (disable_all || form.elements["wlanDisabled"].value == "ON") {
		disableCheckBox(form.elements["disableWPS"]);
		disableButton(form.elements["save"]);
		disableButton(form.elements["reset"]);  
	}
	if (disable_all || form.elements["disableWPS"].checked || form.elements["wlanDisabled"].value == "ON") {	 	
		disableButton(form.elements["triggerPBC"]);
  	}
	else {
		enableButton(form.elements["triggerPBC"]);
	}
	disableRadioGroup(form.elements["config"]);	 
	return true;
}

function saveChangesWPS(form)
{
	var wps_enc_status;
	
	if (wps20 && wpsUseVersion != 0)
	{
	    wps_enc_status = check_wps_enc(encrypt, enable1x, wpa_auth, hidden_ssid, wpa_cipher, wpa2_cipher, wps20, wpa3_disable_wps);
	}
	else
	{
		wps_enc_status = check_wps_enc(encrypt, enable1x, wpa_auth, hidden_ssid, wpa_cipher, wpa2_cipher, wpsUseVersion, wpa3_disable_wps);
	}
	if (wps_enc_status) {
		alert('<% multilang(LANG_WPS2_0_DOES_NOT_SUPPORT_THIS_ENCRYPTION_MODE); %>');
		return false;
	}
	form.save.isclick = 1;
	postTableEncrypt(form.postSecurityFlag, form);
   	return true;
}

function updatewpsUseVersionIndex()
{
	wpsUseVersion=document.formWsc.wpsUseVersion.selectedIndex;
}

function show_password()
{
	var x= document.formWsc.wps_pass;
    if (x.type == "password") {
        x.type = "text";
    } else {
        x.type = "password";
    }
}
</script>
</head>

<body>
<div class="intro_main ">
	<p class="intro_title"><% multilang(LANG_WI_FI_PROTECTED_SETUP); %></p>
	<p class="intro_content"><% multilang(LANG_PAGE_DESC_WPS_SETTING); %></p>
</div>

<form action=/boaform/formWsc method=POST name="formWsc">
<div class="data_common data_common_notitle">
	<table>
		<input type=hidden name="wlanDisabled" value=<% wlanStatus(); %>>
		<script>
			<% checkWrite("wlanMode"); %>  
			<% checkWrite("wpsVer"); %>
			<% checkWrite("wpsVerConfig"); %>
			<% checkWrite("wpa3_disable_wps"); %>
			if (mode == 0 || mode == 3)
			{
				if (wps20)
				{
					disable_all = check_wps_enc(encrypt, enable1x, wpa_auth, hidden_ssid, wpa_cipher, wpa2_cipher, wpsUseVersion, wpa3_disable_wps);
				}
				else
				{
					disable_all = check_wps_enc(encrypt, enable1x, wpa_auth, hidden_ssid, wpa_cipher, wpa2_cipher, wps20, wpa3_disable_wps);
				}
			} else {
				disable_all = check_wps_wlanmode(mode, is_adhoc);
			}
		</script>
		<tr>
			<th width="100%" colspan=3>
				<input type="checkbox" name="disableWPS" value="ON" <% checkWrite("wscDisable"); %> ONCLICK="checkWPSstate(document.formWsc)">&nbsp;&nbsp;<% multilang(LANG_DISABLE_WPS); %>
			</th>
		</tr>
		<script>
			if (isClient) {
				document.write("</table>\n");
				document.write("<span id = \"hide_div\" class = \"off\">\n");
				document.write("<table border=\"0\" width=500>\n");
			}
		</script>
		<tr>
			<th width="40%">WPS <% multilang(LANG_STATUS); %>:</th>  
			<td width="60%">
				<input type="radio" name="config" value="on" <% checkWrite("wscConfig-1"); %>><% multilang(LANG_CONFIGURED); %>&nbsp;&nbsp;
				<input type="radio" name="config" value="off" <% checkWrite("wscConfig-0"); %>><% multilang(LANG_UNCONFIGURED); %>
			</td>  
		</tr>
		<script>
			if (isClient) {
				document.write("</table>\n");
				document.write("</span>\n");
				document.write("<table border=\"0\" width=500>\n");
			}
		</script>
		<script>
			if (wps20 && wps_version_configurable)
				document.write("<tr>");
			else
				document.write("<tr style=\"display: none;\">");
		</script>
			<th width="40%">WPS <% multilang(LANG_VERSION); %>:</th>  
			<td width="60%">
				<select size="1" name="wpsUseVersion" onChange="updatewpsUseVersionIndex()"><% checkWrite("wpsUseVersion"); %></select>
				<SCRIPT>document.formWsc.wpsUseVersion.selectedIndex = wpsUseVersion;</SCRIPT>
			</td>  
		</tr>
	<!-- for brute force attack unlock --> 
		<tr <% checkWrite("wlan_qtn_hidden_function"); %>>
			<th width="40%"><% multilang(LANG_AUTO_LOCK_DOWN_STATE); %>:</th>
			<td width="60%">  	
			<script>
				if (autolockdown_stat) {
					document.write("<% multilang(LANG_LOCKED); %>");
				}else{
					document.write("<% multilang(LANG_UNLOCKED); %>");  
				}
			</script> 
			&nbsp;&nbsp;
	  		<input type="submit" value="<% multilang(LANG_UNLOCK); %>" name="unlockautolockdown" onClick="return unlockdownClicked(this)" class="inner_btn">
			</td>  
		</tr>
		<script>
		  if (!isClient) {
			document.write("</table>\n");
			document.write("<span id = \"hide_div\" class = \"off\">\n");
			document.write("<table>\n");
		  }
		</script>
		<script>
		  if (!isClient) {
			document.write("</table>\n");
			document.write("</span>\n");
			document.write("<table border=\"0\" width=500>\n");
		  }
		</script>
		<tr>
			<th width="40%"><% multilang(LANG_PUSH_BUTTON); %> <% multilang(LANG_CONFIGURATION); %>:</th> 
			<td width="60%">
				<input type="submit" value="<% multilang(LANG_START_PBC); %>" name="triggerPBC" onClick="return triggerPBCClicked(this)" class="inner_btn">
			</td>
		</tr>
		<input type="hidden" value="/wlwps.asp" name="submit-url">
		<tr>
			<td width="100%" colspan="2">
				<input type="submit" value="<% multilang(LANG_APPLY_CHANGES); %>" name="save" onClick="return saveChangesWPS(document.formWsc)" class="inner_btn">&nbsp;&nbsp;
				<input type="reset" value="<% multilang(LANG_RESET); %>" name="reset" class="inner_btn">
			</td>
		</tr>
		<script>
			if (disable_all) {
				 document.write("<tr><td colspan=\"2\" height=\"55\"><font size=2><em>");
				if (disable_all == 1)     
					document.write(warn_msg1);
				else if(disable_all == 2)
					document.write(warn_msg2);
				else if(disable_all == 4)
					document.write(warn_msg4);
				else if(disable_all == 5)
					document.write(warn_msg5);
				else if(disable_all == 6)
					document.write(warn_msg6);   	
				else if(disable_all == 7)
					document.write(warn_msg7);
				document.write("</td></tr>"); 	   	
			}
		</script>   
	</table>
</div>
			
<script>
    <% checkWrite("wscConfig-A"); %>
	if (isClient || !isConfig)
		document.write("<span id = \"hide_div\" class = \"off\">\n");
</script>

<div class="column">
	<div class="column_title">
		<div class="column_title_left"></div>
			<p><% multilang(LANG_CURRENT_KEY_INFO); %></p>
		<div class="column_title_right"></div>
	</div>
	<div class="data_common data_vertical">
		<table>
			<tr>
				<th width="30%"><% multilang(LANG_AUTHENTICATION); %></th>
				<th width="20%"><% multilang(LANG_ENCRYPTION); %></th>
				<th colspan=2><% multilang(LANG_KEY); %></th>
			</tr>
			<tr>
				<td width="30%">
					<% checkWrite("wps_auth"); %>
				</td>
				<td width="20%">
					<% checkWrite("wps_enc"); %>
				</td>
				<td width="30%">
					<input type="password" style="border:none;" id="wps_pass" name="wps_pass" size="20" maxlength="64" value="<% getInfo("wps_key"); %>" disabled>
					<br>
					<input type="checkbox" onclick="show_password()" value=0>Show Password
				</td>
			</tr>
		</table>
	</div>
</div>
<script>
	if (isClient)
		document.write("</span>\n");
	checkWPSstate(document.formWsc);
</script>
  
</form>
<br><br>
</body>

</html>
