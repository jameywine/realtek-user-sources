<!DOCTYPE html PUBLIC "-//W3C//Dtd XHTML 1.0 Transitional//EN" "http://www.w3.org/tr/xhtml1/Dtd/xhtml1-Transitional.dtd">
<html>
<head>
<% cmccEnterpriseHtmlCommonHead();%>
<link href="style/default.css" type="text/css" rel="stylesheet" />
<style type="text/css">

</style>

<script type="text/javascript">

<% initProductInfo(); %>

/********************************************************************
**          on document load
********************************************************************/
function on_init()
{
	with ( document.forms[0] )
	{
		vlan[0].checked = true;
		if(vlan_enbale)
		{
			vlan[1].checked = true;
			typelst.style.display="block";
		}
		vlanid4v4.value = _vlanid4v4;
		vlanid4v6.value = _vlanid4v6;
	}
}

function on_action(act)
{
	with ( document.forms[0] )
	{
		if(act == "close")
		{
			vlan[0].checked = true;
			typelst.style.display="none";
		}
		else
		{
			vlan[1].checked = true;
			typelst.style.display="block";
		}
	}
	
}

function on_submit()
{
	//vlan id 0~4095
	with ( document.forms[0] )
	{
		if(vlanid4v4.value == "" || vlanid4v6.value == "")
		{
			alert("vlan id不能为空！");
			return;
		}
		if(parseInt(vlanid4v4.value, 10) >4095 ||parseInt(vlanid4v4.value, 10)<0 || parseInt(vlanid4v6.value, 10)>4095 || parseInt(vlanid4v6.value, 10).value<0)
		{
			alert("vlan id的范围是0~4095！");
			return;
		}
	}
	document.vlan_cfg.submit();	
}

Ont.CurMainMenu = "network";
Ont.CurSubMenu = "vlan";

function WebInit()
{
}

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

	$S("XWebPageName", Ont.CurSubMenu);
	$("#XForm").attr("action", "/boaform/formVlanCfg");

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

<div id="x_url_filter" class="x_main_content">
<div class="x_sub_title">VLAN设置</div>
<br>
	<form id="form" action=/boaform/formVlanCfg method=POST name="vlan_cfg">
		<table border=0  cellspacing=0 cellpadding=0>
			<tr>
				<td width=120>VLAN:</td>
				<td width=350>
				<input type="radio" name=vlan value=0 onclick="on_action('close')">禁用&nbsp;&nbsp;
				<input type="radio" name=vlan value=1 onclick="on_action('open')">启用</td>
			</tr>
		</table>
		<br>

		<table id="typelst" class="table1_bg_nowidth" border="1" width = "200px" cellpadding="0" cellspacing="0" style="display:none;">
			<tr class="hd" align="center">
				<td width="100px">协议类型</td>
				<td width="100px">VLAN ID</td> 
			</tr>
			<tr class="hd" align="center">
				<td width="100px">0x0800</td>
				<td width="100px">
					<input type="text" id ="vlanid4v4" name="vlanid4v4" maxlength="4" size="4" value="0">
				</td> 
			</tr>
			<tr class="hd" align="center">
				<td width="100px">0x86DD</td>
				<td width="100px">
					<input type="text" id ="vlanid4v6" name="vlanid4v6" maxlength="4" size="4" value="0">
				</td> 
			</tr>
		</table>
		<br>
		
		<div id="div_save" class="x_form_save">
			<input type="button" id="btn_save" class="btn_save" onClick='on_submit()' value="确定" />
			<input type="hidden" name="submit-url" value="/vlan.asp">	
		</div>

		<script> 
			<% initPage("vlan4ipv6"); %>
			on_init();
		</script>
	</form>
</div> <!-- end of div[content] -->

</div>

</div>

</body>
</html>

