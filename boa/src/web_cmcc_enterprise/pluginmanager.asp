<!DOCTYPE html PUBLIC "-//W3C//Dtd XHTML 1.0 Transitional//EN" "http://www.w3.org/tr/xhtml1/Dtd/xhtml1-Transitional.dtd">
<html>
<head>
<% cmccEnterpriseHtmlCommonHead();%>
<style type="text/css">

</style>

<script type="text/javascript">

<% initProductInfo(); %>


</script>

<script type="text/javascript">

Ont.CurMainMenu = "application";
Ont.CurSubMenu  = "osgi_plugins";

function WebInit()
{
	sji_docinit(document);
	
	on_init();
	
	RecalcHelpHeight();
	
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

	$S("XWebPageName", Ont.CurSubMenu);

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

function on_init()
{
	with (document.forms[0]) {
		logDisplay.innerHTML = "";
		
		/* 
		if(!syslog){
			dispLevel.disabled = true;
			return;
		}*/
		for (var i = 0; i < rcs.length; i++) 
		logDisplay.innerHTML += rcs[i][0] + "&nbsp;" + rcs[i][1] + "\n";
	}
}
var rcs = new Array();
<% bundleLogList(); %>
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
<input id="XWebPageName" name="XWebPageName" type="hidden" value="" />




<script type="text/javascript">WriteMainTitle("<% multilang(LANG_BUNDLE_STATE); %>", "osgi_plugins");</script>
<div id="x_osgi_plugins" class="x_main_content">
<form id="form" action="/boaform/formPlugins" method=POST name="plugins">
<div class="x_sub_title"><% multilang(LANG_BUNDLE_STATE); %></div>
<div class="x_form_area">
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_text" id="display_log"><% multilang(LANG_THIS_PAGE_IS_USED_TO_MANAGE_OSGI_BUNDLES); %></li>
	</ul>
	<div id="L2tpTableContainer">
	<table class="x_table">
		<tr>
			<th align=center width="10%"><% multilang(LANG_BUNDLE_NAME); %></th>
			<th align=center width="5%"><% multilang(LANG_STATE); %></th>
		</tr>
		<% showPreBundles(); %>
	</table>
	</div>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_text" id="display_log"><% multilang(LANG_BUNDLE_LOG); %></li>
	</ul>
	<tr>
		<td colspan="2"><textarea class="X_LOG_TEXT" id="logDisplay" name="logDisplay" style="WIDTH:453px;HEIGHT:521px;" wrap="hard" edit="OFF" readonly="readonly" wrap="OFF"></textarea>
		</td>
	</tr>
</div>
<div class="x_form_save">
		<input type="button" id="btn_refresh" class="btn_cancel" value="<% multilang(LANG_REFRESH); %>" onClick="onCancel()"/>
		<input type="hidden" name="submit-url" value="/pluginmanager.asp">
	</div> 
</form>

</div>


<div style="clear:both;"></div>

</div> <!-- end of div[content] -->

</div>

</div>

</body>
</html>



