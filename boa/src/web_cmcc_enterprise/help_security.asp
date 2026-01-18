
<% cmccEnterpriseHtmlCommonHead();%>
<style type="text/css">
</style>

<script type="text/javascript">
Ont.CurMainMenu = "help";
Ont.CurSubMenu  = "help_security";

<% initProductInfo(); %>

function WebInit()
{
	$("#btn_save").hide();
	$("#btn_cancel").hide();
	if(Ont.CurLoginUser == 1)
		$("#help_ip_filter").hide();
	
	initHelpContent();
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
	$("#XForm").attr("action", "/GponForm/" + Ont.CurSubMenu + "_Form");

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
	var webdevicename=Ont.Webdevicename + " <% multilang(LANG_INTEGRATED_ENTERPRISE_GATEWAY); %>";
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
		<div id="dev_info"><% multilang(LANG_TERM_MODEL); %>：<span id="device_name"></span></div>
		<div id="user_info"><% multilang(LANG_WELCOME); %>，<span id="login_username"></span>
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

<form id="XForm" name="XForm" method="post" action="">
<input id="XWebPageName" name="XWebPageName" type="hidden" value="" />



<script type="text/javascript">WriteMainTitle("<% multilang(LANG_HELP_URLFILTER); %>", "help_urlfilter");</script>
<div id="x_help_urlfilter" class="x_main_content">
<div class="x_sub_title"><% multilang(LANG_HELP_URLFILTER); %></div>
<div class="x_form_area">
<div class="help_info">
<ul>
	<li>
		<p><% multilang(LANG_MENU_SECURITY_URLFILTER); %></p>
		<p><% multilang(LANG_HELP_URLFILTER_DESCRIPTION); %></p>
	</li>
</ul>
</div>
</div>
</div>

<script type="text/javascript">WriteMainTitle("<% multilang(LANG_HELP_FIREWALL); %>", "help_firewall");</script>
<div id="x_help_firewall" class="x_main_content">
<div class="x_sub_title"><% multilang(LANG_HELP_FIREWALL); %></div>
<div class="x_form_area">
<div class="help_info">
<ul>
	<li>
		<p><% multilang(LANG_SECURITY_LEVEL); %></p>
		<p><% multilang(LANG_HELP_SECURITY_LEVEL_DESCRIPTION); %></p>
	</li>
	<li>
		<p><% multilang(LANG_ATTACK_PROTECT); %></p>
		<p><% multilang(LANG_HELP_ATTACK_PROTECT_DESCRIPTION); %></p>
	</li>
</ul>
</div>
</div>
</div>

<script type="text/javascript">WriteMainTitle("<% multilang(LANG_HELP_MACFILTER); %>", "help_mac_filter");</script>
<div id="x_help_mac_filter" class="x_main_content">
<div class="x_sub_title"><% multilang(LANG_HELP_MACFILTER); %></div>
<div class="x_form_area">
<div class="help_info">
<ul>
	<li>
		<p><% multilang(LANG_MAC_FILTER_SETUP); %></p>
		<p><% multilang(LANG_HELP_MAC_FILTER_SETUP_DESCRIPTION); %></p>
	</li>
</ul>
</div>
</div>
</div>

<script type="text/javascript">WriteMainTitle("<% multilang(LANG_HELP_IPFILTER); %>", "help_ip_filter");</script>
<div id="x_help_ip_filter" class="x_main_content">
<div class="x_sub_title"><% multilang(LANG_HELP_IPFILTER); %></div>
<div class="x_form_area">
<div class="help_info">
<ul>
	<li>
		<p><% multilang(LANG_MENU_SECURITY_IPFILTER); %></p>
		<p><% multilang(LANG_HELP_VOIP_DIAL_PLAN_CFG_DESCRIPTION); %></p>
	</li>
</ul>
</div>
</div>
</div>


<div id="div_save" class="x_form_save">
	<input type="button" id="btn_save" class="btn_save" value="<% multilang(LANG_APPLY_CHANGES); %>" />
	<input type="button" id="btn_cancel" class="btn_cancel" value="<% multilang(LANG_CANCEL); %>" />
</div>

</form>
<div style="clear:both;"></div>

</div> <!-- end of div[content] -->

</div>

</div>

</body>
</html>


