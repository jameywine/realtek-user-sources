<!DOCTYPE html PUBLIC "-//W3C//Dtd XHTML 1.0 Transitional//EN" "http://www.w3.org/tr/xhtml1/Dtd/xhtml1-Transitional.dtd">
<html>
<head>
<% cmccEnterpriseHtmlCommonHead();%>
<style type="text/css">

</style>

<script type="text/javascript">
var wlanDisabled;
var dotIEEE80211r;
var encrypt;
var ft_enable;
var ft_mdid;
var ft_r0kh_id;
var _wlanDisabled=[[], []];
var _dotIEEE80211r=[[], []];
var _encrypt=[[], []];
var _ft_enable=[[], []];
var _ft_mdid=[[], []];
var _ft_r0kh_id=[[], []];
var ssid_num;

<% initPage("wlftdual"); %>

function enable_80211r_setting()
{
	if ((dotIEEE80211r==false) || ($("#ft_enable").val()=="0")) {
		$("#ft_mdid").attr("disabled", true);
		$("#ft_r0kh_id").attr("disabled", true);
	} else {
		$("#ft_mdid").attr("disabled", false);
		$("#ft_r0kh_id").attr("disabled", false);
	}
}

function load_80211r_setting()
{
	$("#ft_enable").get(0).selectedIndex = ft_enable;
	$("#ft_mdid").val(ft_mdid);
	$("#ft_r0kh_id").val(ft_r0kh_id);
	enable_80211r_setting();
}

function check_80211r_setting(obj)
{
	var i, len;
	
	//check MDID
	if ($("#ft_mdid").val().length != 4) {
		alert("无效的 MDID");
		d$("#ft_mdid").focus();
		return false;
	}
	for (i=0; i<len; i++) {
		if (is_hex($("#ft_mdid").val().charAt(i)) == false) {
			alert("无效的十六进制数字");
			$("#ft_mdid").focus();
			return false;
		}
	}
	
	// check NAS identifier
	len = $("#ft_r0kh_id").val();
	if (len<1 || len>48)
	{
		alert("无效的 NAS 标识符 (1 ~ 48 个字符)");
		$("#ft_r0kh_id").focus();
		return false;
	}
	obj.isclick = 1;

	return true;
}

function is_hex(ch)
{
	if ((ch>='0' && ch<='9') || (ch>='a' && ch<='f') || (ch>='A' && ch<='F'))
		return true;
	else
		return false;
}

function LoadSetting(wlan_change)
{
    var wlan_idx = $("#wlan_idx").val();
    var ssid_index;

    if(wlan_change == 0)
    	ssid_index = $("#ssid_idx").get(0).selectedIndex;
    else
    	ssid_index = 0;

	if(wlan_change == 1){
	   	$("#ssid_idx").empty();
		for(i=0;i<ssid_num;i++)
		{	
			var name="SSID"+((wlan_idx*ssid_num + i+1).toString());
			$("#ssid_idx").append("<option value='"+(i)+"'>"+name+"</option>");
		}
	}
	$("#ssid_idx").val(ssid_index);

	wlanDisabled = _wlanDisabled[wlan_idx][ssid_index];
	encrypt = _encrypt[wlan_idx][ssid_index];
	dotIEEE80211r = _dotIEEE80211r[wlan_idx][ssid_index];
	ft_enable = _ft_enable[wlan_idx][ssid_index];
	ft_mdid = _ft_mdid[wlan_idx][ssid_index];
	ft_r0kh_id = _ft_r0kh_id[wlan_idx][ssid_index];
	
	if((wlanDisabled == 0) && ((encrypt == 4) || (encrypt == 6))){
		dotIEEE80211r = true;
		$("#ft_enable").attr("disabled", false);
	}
	else{
		dotIEEE80211r = false;
		$("#ft_enable").attr("disabled", true);
	}

	//enable_80211r_setting();
	load_80211r_setting();
}

</script>

<script type="text/javascript">

Ont.CurMainMenu = "network";
Ont.CurSubMenu  = "wifi_ft";

<% initProductInfo(); %>

function WebInit()
{	
	if(Ont.WifiNum == 1){
		$("#wlan_ft1").hide();
		$("#wlan_ft0 a").text("802.11R 配置");
		$(".x_sub_title").text("802.11R 配置");
	}
	
	$("#ft_enable").change(function(){
		enable_80211r_setting();
	});
	
	$("#btn_save").click(function() {
		check_80211r_setting();
	});

	$("#wlan_idx").change(function() {
		LoadSetting(1);
	});

	$("#ssid_idx").change(function() {
		LoadSetting(0);
	});
}

function WebCheckWlanIdx()
{
	var title = $(".x_main_title_active").attr("id");
	var index = title.charAt(title.length-1);

	WriteWlanIdx(index);
}

</script>
<script type="text/javascript">

$(function() {

	if (window.top.location.href == window.location.href)
	{
		window.location.href = "/index.html";
		return;
	}

	$.each(Ont.MainMenu, function(mi, mv){
		if (mv.id == Ont.CurMainMenu)
		{
			/*
			if (mv.id == "help")
			{
				initHelpMenu(mv.submenu);
			}
			*/
			$.each(mv.submenu, function(smi, smv){
				if (smv.id == Ont.CurSubMenu)
				{
					if (!isSubMenuShow(smv))
					{
						window.top.location.href = "/admin/login.asp";
					}
					return false;
				}
			});
			return false;
		}
	});

	window.Ont.InitProvince();

	WriteMainMenu();
	WriteSubMenu();
	WebInit();
	initMainContent();
	WebCheckWlanIdx();	

	$S("XWebPageName", Ont.CurSubMenu);
	$("#XForm").attr("action", "/boaform/admin/formEntFt");

	setTimeout(function(){window.top.location.href = "logout.html";}, Ont.LogoutTimeout);
	
	$("#logout").click(function() {
		window.top.location.href = "logout.html";
	});
	$("#btn_cancel").click(function() {
		onCancel();
	});

	$("#login_username").html(Ont.CurUserName);
	$("#logout").html(Ont.StrLogout);
	//$("#ont_name").html(Ont.StrOntName);
	//$("#ont_model").html(Ont.StrOntModel.replace("/(^_*)|(_*$)/g", ""));

	$(".x_table tr:nth-child(even)").addClass("even");
	$(".x_table tr:nth-child(odd)").addClass("odd");
	var webdevicename=Ont.Webdevicename + "融合企业网关";
	$("#device_name").html(webdevicename);

});

function onCancel()
{
	//window.location.reload();
	WebCheckWlanIdx();
}

</script>
</head>
<body id="x_root_body">
<div id="header">
	<div id="logo"></div>
	<div id="header_info">
		<div id="dev_info">终端型号：<span id="device_name"></span></div>
		<div id="user_info">欢迎您，<span id="login_username">admin</span>
		<a href="#" id="logout"></a>
		</div>
	</div>
</div>

<div id="menu">
	<div id="main_menu"></div>
</div>

<div id="container">

<div id="nav">
	<div id="nav_header"></div>
	<div id="sub_menu"></div>
</div>

<div id="maincontent">

<div id="content">
<div id="errmessage" class="x_message"></div>
<form id="XForm" name="XForm" method="post" action="">
<input id="XWebPageName" name="XWebPageName" type="hidden" value="" />

<script type="text/javascript">WriteMainTitleWithWlanIdx("802.11R 2G 配置", "wlan_ft", "0");</script>
<script type="text/javascript">WriteMainTitleWithWlanIdx("802.11R 5G 配置", "wlan_ft", "1");</script>
<div id="x_wlan_ft0" class="x_main_content">
<div class="x_sub_title">802.11R 2G 配置</div>
</div>
<div id="x_wlan_ft1" class="x_main_content">
<div class="x_sub_title">802.11R 5G 配置</div>
</div>

<div class="x_form_area">
	<ul class="x_form_line" onmouseover="$H('选择要配置的SSID');" onmouseout="$H();">
		<li class="x_form_caption">SSID列表：</li>
		<li class="x_form_input">
			<select id="ssid_idx" name="ssid_idx" style="width:60px">
				<option value="0" selected="selected">SSID1</option>
			</select>
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('启用 802.11R');" onmouseout="$H();">
		<li class="x_form_caption">启用 802.11R：</li>
		<li class="x_form_input"><select id="ft_enable" name="ft_enable" style="width:60px">
		<option value="0" selected="selected">关闭</option>
		<option value="1">开启</option>
		</select>
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('Mobility Domain ID');" onmouseout="$H();">
		<li class="x_form_caption">Mobility Domain ID：</li>
		<li class="x_form_input"><input type="text" id="ft_mdid" name="ft_mdid" style="width:200px" maxlength="4" value="A1B2"/>
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('NAS identifier');" onmouseout="$H();">
		<li class="x_form_caption">NAS identifier：</li>
		<li class="x_form_input"><input type="text" id="ft_r0kh_id" name="ft_r0kh_id" style="width:200px" maxlength="48" value="www.realtek.com.tw"/>
		</li>
	</ul>
</div>

<div id="div_save" class="x_form_save">
	<input type="text" style="display: none;" id="wlan_idx" name="wlan_idx" value="0" />
	<input type="hidden" value="/wifi_ft.asp" id="submit-url" name="submit-url" />
	<input type="submit" id="btn_save" class="btn_save" value="确定" />
	<input type="button" id="btn_cancel" class="btn_cancel" value="取消" />
</div>

</form>
<div style="clear:both;"></div>

</div> <!-- end of div[content] -->

</div> <!-- end of div[maincontent] -->

</div> <!-- end of div[container] -->

</body>
</html>

