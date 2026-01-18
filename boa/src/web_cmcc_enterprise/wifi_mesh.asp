<!DOCTYPE html PUBLIC "-//W3C//Dtd XHTML 1.0 Transitional//EN" "http://www.w3.org/tr/xhtml1/Dtd/xhtml1-Transitional.dtd">
<html>
<head>
<% cmccEnterpriseHtmlCommonHead();%>
<style type="text/css">

</style>

<script type="text/javascript">
var wlanModuleEnable = <% checkWrite("wlan_module_enable"); %>;
var wlanDisabled;
var wlanMode;
var mesh_enable;
var mesh_id;
var mesh_wpaPSK;
var encrypt;
var psk_format;
var crossband;
var _wlanDisabled = Array();
var _wlanMode = Array();
var _mesh_enable = Array();
var _mesh_id = Array();
var _mesh_wpaPSK = Array();
var _encrypt = Array();
var _psk_format = Array();
var _crossband = Array();
var isMeshCrossbandDefined = <% checkWrite("isMeshCrossbandDefined"); %>;

<% initPage("wlmeshdual"); %>

function enable_allEncrypt()
{
  $("#mesh_method").attr("disabled", false);
  $("#mesh_pskFormat").attr("disabled", false);
  $("#mesh_pskValue").attr("disabled", false);
}

function disable_allEncrypt()
{
  $("#mesh_method").attr("disabled", true);
  $("#mesh_pskFormat").attr("disabled", true);
  $("#mesh_pskValue").attr("disabled", true); 
}

function disable_wpa()
{
  $("#mesh_pskFormat").attr("disabled", true);
  $("#mesh_pskValue").attr("disabled", true);
}

function enable_wpa()
{
  $("#mesh_pskFormat").attr("disabled", false);
  $("#mesh_pskValue").attr("disabled", false);
}

function checkState()
{
  	if ($("#mesh_method").get(0).selectedIndex==1)
  		enable_wpa();
  	else
  		disable_wpa();
}

function switch_Mesh(option)
{
	if( option == 1 )	//switch ON
	{
		$("#meshID").attr("disabled", false);
		if( mesh_enable == 0 )
        {
			$("#showACL").attr("disabled", true);
			$("#showInfo").attr("disabled", true);
        }
		else
		{
			$("#showACL").attr("disabled", false);
			$("#showInfo").attr("disabled", false);
		}
		$("#mesh_method").attr("disabled", false);
		checkState();
		$("#mesh_crossband").attr("disabled", false);
	}
	else
	{
		$("#meshID").attr("disabled", true);
		$("#showACL").attr("disabled", true);
		$("#showInfo").attr("disabled", true);
		disable_allEncrypt();
		$("#mesh_crossband").attr("disabled", true);
	}
}

function updateState2()
{
	if( wlanMode <4 || wlanDisabled )
	{			
		$("#btn_save").attr("disabled", true);
		$("#btn_cancel").attr("disabled", true);
		$("#meshID").attr("disabled", true);
		$("#showACL").attr("disabled", true);
		$("#showInfo").attr("disabled", true);
		$("#wlanMeshEnable").attr("disabled", true);
		disable_allEncrypt();
		$("#mesh_crossband").attr("disabled", true);
		return;
	}
	else
	{
		$("#btn_save").attr("disabled", false);
		$("#btn_cancel").attr("disabled", false);
		$("#wlanMeshEnable").attr("disabled", false);
		switch_Mesh($("#wlanMeshEnable").prop("checked") == true? 1:0);
	}
}

function saveChanges_mesh()
{
	if($("#mesh_method").get(0).selectedIndex == 1)
		return check_wpa_psk();

	$("#btn_save").attr("isclick", true);
	return true;
}

function check_wpa_psk()
{
  //missing this function, need to add content

  $("#btn_save").attr("isclick", true);
  return true;
}
function showMeshACLClick(url)
{
	//openWindow(url, 'showMeshACL',620,340 );
	document.location.href = (url);
}

function showMeshInfoClick(url)
{
	//openWindow(url, 'showMeshInfo',620,340 );
	document.location.href = (url);
}

function LoadSetting()
{
    var wlan_idx = $("#wlan_idx").val();

	if(wlanModuleEnable == 0)
		wlanDisabled = 1;
	else
		wlanDisabled = _wlanDisabled[wlan_idx];
	wlanMode = _wlanMode[wlan_idx];
	mesh_enable = _mesh_enable[wlan_idx];
	mesh_id = _mesh_id[wlan_idx];
	mesh_wpaPSK = _mesh_wpaPSK[wlan_idx];
	encrypt = _encrypt[wlan_idx];
	psk_format = _psk_format[wlan_idx];
	crossband = _crossband[wlan_idx];
    
    if( encrypt == 4 )
		$("#mesh_method").get(0).selectedIndex = 1;
    else
		$("#mesh_method").get(0).selectedIndex = 0;

	if(isMeshCrossbandDefined == 1) {	
		$("#meshcrossband").show();
		$("#mesh_crossband").get(0).selectedIndex = crossband;
	}
	else {
		$("#meshcrossband").hide();
	}

	$("#meshID").val(mesh_id);
	$("#mesh_pskValue").val(mesh_wpaPSK);
	$("#wlanMeshEnable").attr("checked", (mesh_enable == 1) ? true : false);
    updateState2();
}

function GetURLParameter(sParam)
{
	var sPageURL = decodeURIComponent(window.location.search.substring(1));
	var sURLVariables = sPageURL.split('&');
	for (var i = 0; i < sURLVariables.length; i++)
	{
		var sParameterName = sURLVariables[i].split('=');
		if (sParameterName[0] == sParam)
		{
			sParameterName[1];
			
			return;
		}
	}
}

</script>

<script type="text/javascript">

Ont.CurMainMenu = "network";
Ont.CurSubMenu  = "wifi_mesh";

<% initProductInfo(); %>

function WebInit()
{
	if(Ont.WifiNum == 1){
		$("#wlan_mesh1").hide();
		$("#wlan_mesh0 a").text("MESH 配置");
		$(".x_sub_title").text("MESH 配置");
	}
	
	$("#wlanMeshEnable").click(function(){
		updateState2();
	});
	
	$("#btn_save").click(function() {
		saveChanges_mesh();
	});
	
	$("#showACL").click(function() {
		if(Ont.WifiNum == 1)
			showMeshACLClick('/wifi_mesh_acl.asp');
		else
			showMeshACLClick('/wifi_mesh_acl.asp?wlan_idx='+$("#wlan_idx").val());
	});
	
	$("#showInfo").click(function() {
		if(Ont.WifiNum == 1)
			showMeshACLClick('/wifi_mesh_info.asp');
		else
			showMeshInfoClick('/wifi_mesh_info.asp?wlan_idx='+$("#wlan_idx").val());
	});

	$("#mesh_method").change(function() {
		checkState();
	});

	$("#wlan_idx").change(function() {
		LoadSetting();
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
	$("#XForm").attr("action", "/boaform/admin/formMeshSetup");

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

<script type="text/javascript">WriteMainTitleWithWlanIdx("MESH 2G 配置", "wlan_mesh", "0");</script>
<script type="text/javascript">WriteMainTitleWithWlanIdx("MESH 5G 配置", "wlan_mesh", "1");</script>
<div id="x_wlan_mesh0" class="x_main_content">
<div class="x_sub_title">MESH 2G 配置</div>
</div>
<div id="x_wlan_mesh1" class="x_main_content">
<div class="x_sub_title">MESH 5G 配置</div>
</div>

<div class="x_form_area">
	<ul class="x_form_line" onmouseover="$H('启用 Mesh');" onmouseout="$H();">
		<li class="x_form_caption">启用 Mesh：</li>
		<li class="x_form_input"><input type="checkbox" id="wlanMeshEnable" name="wlanMeshEnable" value="ON"/>
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('Mesh ID');" onmouseout="$H();">
		<li class="x_form_caption">Mesh ID：</li>
		<li class="x_form_input"><input type="text" id="meshID" name="meshID" style="width:200px" maxlength="32" />
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('安全设置');" onmouseout="$H();">
		<li class="x_form_caption">安全设置：</li>
		<li class="x_form_input">
			<select id="mesh_method" name="mesh_method" style="width:200px">
				<option value="0" selected="selected">None</option>
				<option value="4">WPA2 (AES)</option>
			</select>
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('预认证共享密钥格式');" onmouseout="$H();">
		<li class="x_form_caption">预认证共享密钥格式：</li>
		<li class="x_form_input">
			<select id="mesh_pskFormat" name="mesh_pskFormat" style="width:200px">
				<option value="0" selected="selected">Passphrase</option>
				<option value="1">Hex (64 characters)</option>
			</select>
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('预认证共享密钥');" onmouseout="$H();">
		<li class="x_form_caption">预认证共享密钥：</li>
		<li class="x_form_input"><input type="password" id="mesh_pskValue" name="mesh_pskValue" style="width:200px" maxlength="64" />
		</li>
	</ul>
	<ul id="meshcrossband" style="display:none" class="x_form_line" onmouseover="$H('Mesh Crossband');" onmouseout="$H();">
		<li class="x_form_caption">Mesh Metric Refine：</li>
		<li class="x_form_input">
		<select id="mesh_crossband" name="mesh_crossband" style="width:60px">
        <option value="0" selected="selected">关闭</option>
        <option value="1">开启</option>
        </select>
		</li>
	</ul>
</div>

<div id="div_save" class="x_form_save">
	<input type="text" style="display: none;" id="wlan_idx" name="wlan_idx" value="0" />
	<input type="hidden" value="/wifi_mesh.asp" id="submit-url" name="submit-url" />
	<input type="submit" id="btn_save" class="btn_save" value="确定" />
	<input type="button" id="btn_cancel" class="btn_cancel" value="取消" />
	<input type="button" value="存取控制" id="showACL" name="showACL" class="btn_save" />
	<input type="button" value="显示资讯" id="showInfo" name="showInfo" class="btn_save" />
</div>

</form>
<div style="clear:both;"></div>

</div> <!-- end of div[content] -->

</div> <!-- end of div[maincontent] -->

</div> <!-- end of div[container] -->

</body>
</html>

