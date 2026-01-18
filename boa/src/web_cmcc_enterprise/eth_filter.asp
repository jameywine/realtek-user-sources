<!DOCTYPE html PUBLIC "-//W3C//Dtd XHTML 1.0 Transitional//EN" "http://www.w3.org/tr/xhtml1/Dtd/xhtml1-Transitional.dtd">
<html xmlns="http://www.w3.org/1999/xhtml"><head>
<% cmccEnterpriseHtmlCommonHead(); %>

<style type="text/css">

</style>

<script type="text/javascript">
<% initProductInfo(); %>

var cgi = new Object();
var prot_all = [1, 2, 4, 8];
var prot_string_all = ["IPv4oE", "PPPoE", "ARP", "IPv6oE"];
var port_filter_status = new Array();

port_filter_status[0]={name:"LAN1", prot:"0"};
port_filter_status[1]={name:"LAN2", prot:"0"};
port_filter_status[2]={name:"LAN3", prot:"0"};
port_filter_status[3]={name:"SSID1", prot:"0"};
port_filter_status[4]={name:"SSID2", prot:"0"};
port_filter_status[5]={name:"SSID3", prot:"0"};
port_filter_status[6]={name:"SSID4", prot:"0"};
<% initPagePortFilter(); %>

</SCRIPT>

</script>

<script type="text/javascript">

Ont.CurMainMenu = "security";
Ont.CurSubMenu = "eth_filter";

function protocal_decode(prot)
{
	var prot_string = "";
	var first=1;
	for(var i = 0;i < prot_all.length; i++)
	{
		if(prot&prot_all[i])
		{
			if(first)
			{
				prot_string += prot_string_all[i];
				first = 0;
			}
			else prot_string += "," + prot_string_all[i];
		}
	}
	return prot_string;
}
function addline(index)
{
	var newline;
	newline = document.getElementById('port_filter_table').insertRow(-1);
	newline.nowrap = true;
	newline.vAlign = "top";
	newline.align = "center";
	newline.onclick = function(){on_choose_port(index,port_filter_status[index].prot)};
	newline.setAttribute("class","white");
	newline.setAttribute("className","white");
	newline.insertCell(-1).innerHTML = port_filter_status[index].name;
	newline.insertCell(-1).innerHTML = protocal_decode(port_filter_status[index].prot);

}
function showPortFilterTable()
{
	var num = port_filter_status.length;
	var port = port_filter_status;

	if (num!=0) {
		for (var i=0; i<num; i++) {
			if (port[i] == "SSID_DISABLE") {
				continue;
			}
			addline(i);
		}
	}
	else {
	}
}
function on_choose_port(index, prot)
{
	document.getElementById("filtered_port").value = index;
	document.getElementById("TableUrlInfo").style.display="";
	document.getElementById("port_filtered_port").innerHTML = port_filter_status[index].name;
	document.getElementById("cbIPv4oE").checked=false;
	document.getElementById("cbARP").checked=false;
	document.getElementById("cbPPPoE").checked=false;
	document.getElementById("cbIPv6oE").checked=false;
	for(var i = 0;i < prot_all.length; i++)
	{
		if(prot&prot_all[i])
{
			switch(prot_all[i])
			{
			case 1:
				document.getElementById("cbIPv4oE").checked=true;
			  break;
			case 2:
				document.getElementById("cbPPPoE").checked=true;
			  break;
  			case 4:
				document.getElementById("cbARP").checked=true;
				break;
			case 8:
				document.getElementById("cbIPv6oE").checked=true;
				break;
			default:
			}		
		}
}
}

function ethfilter_web_submit()
{
	$("#XForm").submit();
}

function WebInit()
{
	showPortFilterTable();
	$("#btn_save").click(function(){
		ethfilter_web_submit();
	});
	$("#btn_cancel").click(function(){
		reFresh();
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
	$("#submit-url").ready(function(){
		$("#submit-url").val(window.location.href);
	});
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

	$S("XWebPageName", Ont.CurSubMenu);
	$("#XForm").attr("action", "/boaform/admin/formPortFilterPort");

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
	window.location.reload();
}

</script>
</head>
<body id="x_root_body">
<div id="header">
	<div id="logo"></div>
	<div id="header_info">
		<div id="dev_info">终端型号：<span id="device_name"></span></div>
		<div id="user_info">欢迎您，<span id="login_username"></span>
		<a href="#" id="logout">[退出]</a>
		</div>
	</div>
</div>

<div id="menu">
	<div id="main_menu">
<!---------	
	<ul>
<li id="nav_quickset" style="margin: 0px 8px;"><a href="javascript: ShowPage('quick_register')">快速配置</a></li>
<li id="nav_status" style="margin: 0px 8px;"><a href="javascript: ShowPage('devinfo')">状&nbsp;态</a></li>
<li id="nav_network" style="margin: 0px 8px;"><a href="javascript: ShowPage('wan')">网&nbsp;络</a></li>
<li id="nav_security_act" class="main_menu_current" style="margin: 0px 8px;"><a href="javascript: ShowPage('url_filter')">安&nbsp;全</a></li>
<li id="nav_application" style="margin: 0px 8px;"><a href="javascript: ShowPage('nat')">应&nbsp;用</a></li>
<li id="nav_admin" style="margin: 0px 8px;"><a href="javascript: ShowPage('user')">管&nbsp;理</a></li>
<li id="nav_diagnosis" style="margin: 0px 8px;"><a href="javascript: ShowPage('diag')">诊&nbsp;断</a></li>
<li id="nav_help" style="margin: 0px 8px;"><a href="javascript: ShowPage('help_quick')">帮&nbsp;助</a></li>
<li id="nav_pluginmgr" style="margin: 0px 8px;"><a href="javascript: ShowPage('pluginmanager')">插件管理</a></li>
</ul>
----->
</div>
</div>

<div id="container">

<div id="nav" style="height: 700px;">
	<div id="nav_header">安&nbsp;全</div>
	<div id="sub_menu">
<!---------	
	<ul>
<li id="submenu_url_filter" class="sub_menu"><a href="javascript: ShowPage('url_filter')">广域网访问设置<span class="arrowdown"></span></a>
</li><li id="submenu_firewall" class="sub_menu"><a href="javascript: ShowPage('firewall')">防火墙<span class="arrowdown"></span></a>
</li><li id="submenu_mac_filter_act" class="sub_menu_act"><a href="javascript: ShowPage('mac_filter')">MAC过滤<span class="arrowup"></span></a>
<ul id="ss_menu"><li class="x_main_title_active" id="mac_filter"><a href="javascript: showMainContent('mac_filter')">MAC过滤</a></li></ul></li><li id="submenu_ip_filter" class="sub_menu"><a href="javascript:%20ShowPage('ip_filter')">端口过滤<span class="arrowdown"></span></a>
</li></ul>
----->
</div>
</div>
<div id="maincontent" style="height: 700px;">

<div id="content">
<div id="errmessage" class="x_message"></div>
<form id="XForm" name="XForm" method="post">
<input id="XWebPageName" name="XWebPageName" value="mac_filter" type="hidden">

<script type="text/javascript">WriteMainTitle("以太网过滤", "eth_filter");</script>
<div id="x_eth_filter" class="x_main_content">

<div class="x_sub_title">以太网过滤</div>
<div class="x_form_area">
<form id="XForm" name="XForm" method="post" action="">

	<input type="hidden" id="filtered_port" name="filtered_port">

	<table id="port_filter_table" class="x_table" width="100%" border="1">
	<tr>
		<td width="10%">端口</td>
		<td width="90%">过滤的协议</td>
	</tr>
	</table>
		<div id="TableUrlInfo" style="display:none">
	<table class="x_table" width="100%" border="1">
		<tr>
			<td width="25%">端口</td>
			<td width="75%" id="port_filtered_port"></td>
		</tr>
		<tr>
			<td width="25%">协议</td>
			<td width="75%" id="port_filtered_portocal">
				<input id="cbIPv4oE" name="cbIPv4oE" type="checkbox">IPv4oE
				<input id="cbPPPoE" name="cbPPPoE" type="checkbox">PPPoE
				<input id="cbARP" name="cbARP" type="checkbox">ARP
				<input id="cbIPv6oE" name="cbIPv6oE" type="checkbox">IPv6oE
			</td>
		</tr>
	</table>
	<br>
</div>
	<input type="hidden" id="action" name="action" value="apply">
	<input id="submit-url" type="hidden" name="submit-url" value="">
</form>
</div>
</div>

<div id="div_save" class="x_form_save">
	<input id="btn_save" class="btn_save" value="确定" type="button">
	<input id="btn_cancel" class="btn_cancel" value="取消" type="button">
</div>

</form>
<div style="clear:both;"></div>

</div> <!-- end of div[content] -->

</div>

</div>





</body></html>
