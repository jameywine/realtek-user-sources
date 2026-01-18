
<% cmccEnterpriseHtmlCommonHead();%>
<style type="text/css">

</style>

<script type="text/javascript">
Ont.CurMainMenu = "help";
Ont.CurSubMenu  = "help_admin";

<% initProductInfo(); %>

function WebInit()
{
	$("#btn_save").hide();
	$("#btn_cancel").hide();
	
	initHelpContent();
	
	if (Ont.CurLoginUser == 1)
	{
		$("#help_tr069").hide();
	}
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



<script type="text/javascript">WriteMainTitle("<% multilang(LANG_HELP_USER); %>", "help_user");</script>
<div id="x_help_user" class="x_main_content">
<div class="x_sub_title"><% multilang(LANG_HELP_USER); %></div>
<div class="x_form_area">
<div class="help_info">
<ul>
	<li>
		<p><% multilang(LANG_MENU_ADMIN_USER); %></p>
		<p><% multilang(LANG_HELP_USER_DESCRIPTION); %></p>
	</li>
</ul>
</div>
</div>
</div>

<script type="text/javascript">WriteMainTitle("<% multilang(LANG_HELP_TR069); %>", "help_tr069");</script>
<div id="x_help_tr069" class="x_main_content">
<div class="x_sub_title"><% multilang(LANG_HELP_TR069); %></div>
<div class="x_form_area">
<div class="help_info">
<ul>
	<li>
		<p><% multilang(LANG_HELP_ITMS_SERVER); %></p>
		<p><% multilang(LANG_HELP_ITMS_SERVER_DESCRIPTION); %></p>
	</li>
	<li>
		<p><% multilang(LANG_HELP_TR069_SETUP); %></p>
		<p><% multilang(LANG_HELP_TR069_SETUP_DESCRIPTION); %></p>
	</li>
</ul>
</div>
</div>
</div>

<script type="text/javascript">WriteMainTitle("<% multilang(LANG_HELP_DEVICE); %>", "help_device");</script>
<div id="x_help_device" class="x_main_content">
<div class="x_sub_title"><% multilang(LANG_HELP_DEVICE); %></div>
<div class="x_form_area">
<div class="help_info">
<ul>
	<li>
		<p><% multilang(LANG_DEVICCE_REBOOT); %></p>
		<p><% multilang(LANG_HELP_DEVICE_REBOOT_DESCRIPTION); %></p>
	</li>
	<li>
		<p><% multilang(LANG_FIRMWARE_UPGRADE); %></p>
		<p><% multilang(LANG_HELP_FIRMWARE_UPGRADE_DESCRIPTION); %></p>
	</li>
	<li>
		<p><% multilang(LANG_FACTORY_DEFAULT); %></p>
		<p><% multilang(LANG_HELP_FACTORY_DEFAULT_DESCRIPTION); %></p>
	</li>
</ul>
</div>
</div>
</div>

<script type="text/javascript">WriteMainTitle("<% multilang(LANG_HELP_NTP); %>", "help_ntp");</script>
<div id="x_help_ntp" class="x_main_content">
<div class="x_sub_title"><% multilang(LANG_HELP_NTP); %></div>
<div class="x_form_area">
<div class="help_info">
<ul>
	<li>
		<p><% multilang(LANG_NTP_SERVER); %></p>
		<p><% multilang(LANG_HELP_NTP_SERVER_DESCRIPTION); %></p>
	</li>
</ul>
</div>
</div>
</div>

<script type="text/javascript">WriteMainTitle("<% multilang(LANG_HELP_LOG); %>", "help_log");</script>
<div id="x_help_log" class="x_main_content">
<div class="x_sub_title"><% multilang(LANG_HELP_LOG); %></div>
<div class="x_form_area">
<div class="help_info">
<ul>
	<li>
		<p><% multilang(LANG_LOG_LEVLE); %></p>
		<p><% multilang(LANG_HELP_LOG_LEVLE_DESCRIPTION); %></p>
	</li>
	<li>
		<p><% multilang(LANG_LOG); %></p>
		<p><% multilang(LANG_HELP_LOG_DESCRIPTION); %></p>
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


