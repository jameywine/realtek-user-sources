<!DOCTYPE html PUBLIC "-//W3C//Dtd XHTML 1.0 Transitional//EN" "http://www.w3.org/tr/xhtml1/Dtd/xhtml1-Transitional.dtd">
<html>
<head>
<% cmccEnterpriseHtmlCommonHead();%>
<style type="text/css">

</style>

<script type="text/javascript">

function on_submit()
{
	return true;
}

function appendWlanIdxToUrl()
{
	var url = $("input[name='submit-url']").val()+"?wlan_idx="+$("input[name='wlan_idx']").val();
	$("input[name='submit-url']").val(url);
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
			$("input[name='wlan_idx']").val(sParameterName[1]);
			if(sParameterName[1]=="1")
				$(".x_sub_title").text("MESH 5G INFO");
			else
				$(".x_sub_title").text("MESH 2G INFO");
			appendWlanIdxToUrl();
			return;
		}
	}
}

</script>

<script type="text/javascript">

Ont.CurMainMenu = "network";
Ont.CurSubMenu  = "wifi_mesh_info";

<% initProductInfo(); %>

function WebInit()
{
	GetURLParameter('wlan_idx');
	
	$("#refresh").click(function(){
		return on_submit();
	});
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

	//$S("XWebPageName", Ont.CurSubMenu);
	//$("#XForm").attr("action", "/boaform/admin/formMeshSetup");

	setTimeout(function(){window.top.location.href = "logout.html";}, Ont.LogoutTimeout);
	
	$("#logout").click(function() {
		window.top.location.href = "logout.html";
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

<div id="x_wlan_mesh_info" class="x_main_content">
<div class="x_sub_title">MESH INFO</div>

<form action=/boaform/admin/formWirelessTbl method=POST name="formWirelessTbl">
<div class="x_form_area">
	<table border=1 width="600" cellspacing=4 cellpadding=0 class="x_table">
		<tr>
    	<td><b>Root :</b>
	    <input type="text" name="rootmac" size="15" maxlength="13" value=" <% wlMeshRootInfo();  %>" disabled="true">
		</td>
		</tr>
	</table>
	<table border=1 width="600" cellspacing=4 cellpadding=0 class="x_table">
		<tr><td align=center colspan="8"><b>Neighbor Table</b></td></tr>
		<% wlMeshNeighborTable(); %>
	</table>
	<table border=1 width="600" cellspacing=4 cellpadding=0 class="x_table">
		<tr><td align=center colspan="8"><b>Routing Table</b></td></tr>
		<% wlMeshRoutingTable(); %>
	</table>
	<table border=1 width="600" cellspacing=4 cellpadding=0 class="x_table">
		<tr><td align=center><b>Portal Table</b></td></tr>
		<% wlMeshPortalTable(); %>
	</table>
	<table border=1 width="600" cellspacing=4 cellpadding=0 class="x_table">
		<tr><td align=center colspan="7"><b>Wireless Station List</b></td></tr>
		<tr><td align=center width="20%"><b>MAC Address</b></td>
		<td align=center width="15%"><b>Tx Packet</b></td>
		<td align=center width="15%"><b>Rx Packet</b></td>
		<td align=center width="10%"><b>Tx Rate (Mbps)</b></td>
		<td align=center width="10%"><b>Power Saving</b></td>
		<td align=center width="15%"><b>Expired Time (s)</b></td>
		<td align=center width="15%"><b>From SSID</b></td></tr>
		<% wirelessOneBandClientList(); %>
	</table>
	<table border=1 width="600" cellspacing=4 cellpadding=0 class="x_table">
		<tr><td align=center colspan="2"><b>Proxy Table</b></td></tr>
			<% wlMeshProxyTable(); %>
	</table>
</div>

<div id="div_save" class="x_form_save">
	<input type="text" style="display: none;" name="wlan_idx" value="0" />
	<input type="hidden" value="/wifi_mesh_info.asp" name="submit-url" />
	<input class="btn_save" id="refresh" type="submit"  value="Refresh">
</div>

</form>

</div>
<div style="clear:both;"></div>

</div> <!-- end of div[content] -->

</div> <!-- end of div[maincontent] -->

</div> <!-- end of div[container] -->

</body>
</html>

