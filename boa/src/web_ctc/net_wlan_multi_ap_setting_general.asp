<html>
<head>
<title>中国电信-WLAN Easy Mesh配置</title>
<meta HTTP-EQUIV='Pragma' CONTENT='no-cache'>
<meta HTTP-equiv="Cache-Control" content="no-cache, must-revalidate">
<meta http-equiv="Content-Type" content="text/html; charset=utf-8">
<META http-equiv=content-script-type content=text/javascript>
<STYLE type=text/css>
@import url(/style/default.css);
</STYLE>
<SCRIPT language="javascript" src="common.js"></SCRIPT>
<script type="text/javascript" src="share.js"></script>
<SCRIPT language="javascript" type="text/javascript">
//var wlan_num =<% getIndex("show_wlan_num"); %> ;

//var wlan1Disabled = 0, wlan2Disabled = 0;
var role=<% getInfo("multi_ap_controller"); %>;
var backhaul_radio=<% checkWrite("backhaul_link"); %>;
var is_agent_enabled = <% checkWrite("is_agent_enabled"); %>;
var is_controller_enabled = <% checkWrite("is_controller_enabled"); %>;
var is_auto_selected = <% checkWrite("is_auto_selected"); %>;
var is_ctc_agent_only = <% checkWrite("is_ctc_agent_only"); %>;

function wpsTrigger(obj)
{
	obj.isclick = 1;
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);

    return true;
}

function loadInfo()
{
	//load role from mib and set radio button accordingly
	if (role == 0) {
		document.getElementById("role_disabled").checked = true;
	} else if (role == 1) {
		document.getElementById("role_controller").checked = true;
		document.getElementById("wsc_trigger").innerHTML   = '<td>'+'WPS Trigger'+':</td><td><input type="submit" value="'+'Start PBC'+'" class="link_bg" name="start_wsc" onClick="return wpsTrigger(this)"></td>';
	} else if ((is_agent_enabled == 1) && (role == 2)) {
		document.getElementById("role_agent").checked = true;
		document.getElementById("wsc_trigger").innerHTML   = '<td>'+'WPS Trigger'+':</td><td><input type="submit" value="'+'Start PBC'+'" class="link_bg" name="start_wsc" onClick="return wpsTrigger(this)"></td>';
	} else if ((is_auto_selected == 1) && (role == 3)) {
		document.getElementById("role_auto").checked = true;
		document.getElementById("wsc_trigger").innerHTML   = '<td>'+'WPS Trigger'+':</td><td><input type="submit" value="'+'Start PBC'+'" class="link_bg" name="start_wsc" onClick="return wpsTrigger(this)"></td>';
	}

	//save role into prev_role
	if (role == 0) {
		document.getElementById("role_prev").value = "disabled";
	} else if (role == 1) {
		document.getElementById("role_prev").value = "controller";
	} else if ((is_agent_enabled == 1) && (role == 2)) {
		document.getElementById("role_prev").value = "agent";
	} else if ((is_auto_selected == 1) && (role == 3)) {
		document.getElementById("role_prev").value = "auto";
	}

	if(is_agent_enabled == 1){
		document.getElementById("agent_div").style.display = "inline-block";
	}
	if(is_controller_enabled == 1){
		document.getElementById("controller_div").style.display = "inline-block";
	}
	if(is_auto_selected == 1){
		document.getElementById("auto_div").style.display = "inline-block";
	}

	if(document.getElementById("controller_backhaul"))
		document.getElementById("controller_backhaul").style.display = "none";
	if(document.getElementById("agent_backhaul"))
		document.getElementById("agent_backhaul").style.display = "none";

	if (role) {
		if (backhaul_radio == 1) {
			if(document.getElementById("controller_backhaul_wlan1"))
				document.getElementById("controller_backhaul_wlan1").checked = true;
			if(document.getElementById("agent_backhaul_wlan1"))
				document.getElementById("agent_backhaul_wlan1").checked = true;
		} else if (backhaul_radio == 2) {
			if(document.getElementById("controller_backhaul_wlan2"))
				document.getElementById("controller_backhaul_wlan2").checked = true;
			if(document.getElementById("agent_backhaul_wlan2"))
				document.getElementById("agent_backhaul_wlan2").checked = true;
		} else {
			if(document.getElementById("controller_backhaul_wlan0"))
				document.getElementById("controller_backhaul_wlan0").checked = true;
			if(document.getElementById("agent_backhaul_wlan0"))
				document.getElementById("agent_backhaul_wlan0").checked = true;
		}

		if (role == 1) {
			if(document.getElementById("controller_backhaul"))
				document.getElementById("controller_backhaul").style.display = "";
			if(document.getElementById("agent_backhaul"))
				document.getElementById("agent_backhaul").style.display = "none";
		} else if ((is_agent_enabled == 1) && (role == 2)) {
			if(document.getElementById("controller_backhaul"))
				document.getElementById("controller_backhaul").style.display = "none";
			if(document.getElementById("agent_backhaul"))
				document.getElementById("agent_backhaul").style.display = "";
		}
	}
}

function resetClick()
{
	location.reload(true);
}

function saveChanges(obj)
{
	if (!document.getElementById("role_disabled").checked) {
		if ("" == document.getElementById("device_name_text").value) {
			alert("Device Name cannot be empty.");
			return false;
		}

		if (document.getElementById("device_name_text").value.length > 32) {
			alert("Device Name should be less or equal to 32 characters.");
			return false;
		}
	}

	var dot11kvDisabled = <% checkWrite("is_dot11kv_disabled"); %>;
	if (dot11kvDisabled && (!document.getElementById("role_disabled").checked)) {
		if(!confirm("11k or/and 11v are not enabled in some interface(s), click OK to enable and continue")){
			return false;
		}
		document.getElementById("needEnable11kv").value = "1";
	}

	var securitySettingWrong = <% checkWrite("is_security_setting_wrong"); %>;
	if (securitySettingWrong && (role == 1)) {
		alert("Something wrong with your security settings.\nPlease be aware that EasyMesh only supports WPA2 with PSK.\nPlease ensure security type is WPA2 and password is not null.");
		return false;
	}

	if (role == 1) {
		var wlan0_map_bss_idx = <% checkWrite("get_map_bss_idx", "0"); %>;
		var wlan1_map_bss_idx = <% checkWrite("get_map_bss_idx", "1"); %>;
		var alert_str = "";
		if (backhaul_radio == 0) {
			if (wlan0_map_bss_idx == 0) {
				alert("Dynamic Backhaul BSS is enabled and NO avaliable interface for EasyMesh Backhaul BSS!");
			} else {
				wlan0_map_bss_idx -= 1;
				alert_str = "Alert: VAP" + wlan0_map_bss_idx + " for Wlan1 and/or Wlan2 will be auto-managed. \nClick OK to continue.";
				if(!confirm(alert_str)){
					return false;
				}
			}
		} else if (backhaul_radio == 1) {
			if (wlan1_map_bss_idx == 0) {
				alert("Dynamic Backhaul BSS is enabled and NO avaliable interface for EasyMesh Backhaul BSS!");
			} else {
				wlan1_map_bss_idx -= 1;
				alert_str = "Alert: VAP" + wlan1_map_bss_idx + " for Wlan1 and/or Wlan2 will be auto-managed. \nClick OK to continue.";
				if(!confirm(alert_str)){
					return false;
				}
			}
		}
	}

	//if (<% checkWrite("needPopupBackhaul"); %> && (role == 1)) {
	//	if(!confirm("Alert: VAP1 for Wlan1 and/or Wlan2 will be auto-managed. \nClick OK to continue.")){
	//		return false;
	//	}
	//}

	if(is_ctc_agent_only == 0){
		var is_bridge_mode = <% checkWrite("is_bridge_mode"); %>;
		if(!is_bridge_mode && (role == 2))
		{
			alert("Not bridge mode for agent, need change to bridge mode!!!");
			return false;
		}
	}
	
	obj.isclick = 1;
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);

    return true;
}

// function isControllerOnChange(){
// 	if (document.getElementById("role_controller").checked == true) {
// 		role = 1;
// 	} else if ((is_agent_enabled == 1) && (document.getElementById("role_agent").checked == true)){
// 		role = 2;
// 	} else {
// 		role = 0;
// 	}
// }
function isControllerOnChange(){
	if (document.getElementById("role_controller").checked == true) {
		role = 1;
		if(document.getElementById("controller_backhaul"))
			document.getElementById("controller_backhaul").style.display = "";
		if(document.getElementById("agent_backhaul"))
			document.getElementById("agent_backhaul").style.display = "none";
	} else if ((is_agent_enabled == 1) && (document.getElementById("role_agent").checked == true)){
		role = 2;
		if(document.getElementById("controller_backhaul"))
			document.getElementById("controller_backhaul").style.display = "none";
		if(document.getElementById("agent_backhaul"))
			document.getElementById("agent_backhaul").style.display = "";
	} else if ((is_auto_selected == 1) && (document.getElementById("role_auto").checked == true)){
		role = 3;
	} else {
		role = 0;
		if(document.getElementById("controller_backhaul"))
			document.getElementById("controller_backhaul").style.display = "none";
		if(document.getElementById("agent_backhaul"))
			document.getElementById("agent_backhaul").style.display = "none";
	}

	if (backhaul_radio == 1) {
		if(document.getElementById("controller_backhaul_wlan1"))
			document.getElementById("controller_backhaul_wlan1").checked = true;
		if(document.getElementById("agent_backhaul_wlan1"))
			document.getElementById("agent_backhaul_wlan1").checked = true;
	} else if (backhaul_radio == 2) {
		if(document.getElementById("controller_backhaul_wlan2"))
			document.getElementById("controller_backhaul_wlan2").checked = true;
		if(document.getElementById("agent_backhaul_wlan2"))
			document.getElementById("agent_backhaul_wlan2").checked = true;
	} else {
		if(document.getElementById("controller_backhaul_wlan0"))
			document.getElementById("controller_backhaul_wlan0").checked = true;
		if(document.getElementById("agent_backhaul_wlan0"))
			document.getElementById("agent_backhaul_wlan0").checked = true;
	}
}

function isBackhaulOnChange(){
	if(role == 1) {
		if (document.getElementById("controller_backhaul_wlan2") && document.getElementById("controller_backhaul_wlan2").checked == true) {
			backhaul_radio = 2;
		} else if (document.getElementById("controller_backhaul_wlan1") && document.getElementById("controller_backhaul_wlan1").checked == true){
			backhaul_radio = 1;
		} else {
			backhaul_radio = 0;
		}
	} else if(role == 2) {
		if (document.getElementById("agent_backhaul_wlan2") && document.getElementById("agent_backhaul_wlan2").checked == true) {
			backhaul_radio = 2;
		} else if (document.getElementById("agent_backhaul_wlan1") && document.getElementById("agent_backhaul_wlan1").checked == true){
			backhaul_radio = 1;
		} else {
			backhaul_radio = 0;
		}
	}
}

</SCRIPT>
</head>

<body onload="loadInfo();">
<blockquote>
<form action=/boaform/formMultiAP method=POST name="MultiAP">
<div align="left" style="padding-left:20px; padding-top:10px">
<table width="400">

	<tr id="device_name">
		<td>Device Name:</td>
		<td>
			<input type="text" id="device_name_text" name="device_name_text" value="<% getInfo("map_device_name"); %>">
		</td>
	</tr>

	<tr id="is_controller">
		<td>Role:</td>
		<td>
		<div id="controller_div" style="display:none">
		<input type="radio" id="role_controller" name="role" value="controller" onclick="isControllerOnChange()">Controller&nbsp;&nbsp;
		</div>
		<div id="agent_div" style="display:none">
		<input type="radio" id="role_agent" name="role" value="agent" onclick="isControllerOnChange()"><% checkWrite("agent_label"); %>&nbsp;&nbsp;
		</div>
		<div id="auto_div" style="display:none">
		<input type="radio" id="role_auto" name="role" value="auto" onclick="isControllerOnChange()">Auto&nbsp;&nbsp;
		</div>
		<input type="radio" id="role_disabled" name="role" value="disabled" onclick="isControllerOnChange()">Disabled</td>
	</tr>
	<% showBackhaulSelection(); %>
	<tr id="wsc_trigger">
	</tr>
  </table>

	<table style="display:none;" id="staticIpTable" border="0" width=640>
		<% dhcpRsvdIp_List();%>
	</table>
<table>
	<tr>
	<td>
      <input type="submit" value="确定" class="link_bg" name="save_apply" onClick="return saveChanges(this)">&nbsp;&nbsp;
      <input type="reset" value="取消" class="link_bg" name="reset" onClick="resetClick()">

	  <input type="hidden" value="/net_wlan_multi_ap_setting_general.asp" name="submit-url">
	  <input type="hidden" value="0" name="needEnable11kv" id="needEnable11kv">
	  <input type="hidden" value="<% getIndex("needPopupBackhaul"); %>" name="needPopupBackhaul">
	  <input type="hidden" value="" name="role_prev" id="role_prev">
	  <input type="hidden" name="postSecurityFlag" value="">
	</td>
	</tr>
 </table>
 </div>
 </form>
 </blockquote>
</body>

</html>
