
<% cmccEnterpriseHtmlCommonHead();%>
<style type="text/css">
</style>

<script type="text/javascript">
Ont.CurMainMenu = "help";
Ont.CurSubMenu  = "help_status";

<% initProductInfo(); %>

function WebInit()
{
	$("#btn_save").hide();
	$("#btn_cancel").hide();
	if(Ont.CurLoginUser == 1)
		$("#help_voipinfo").hide();
	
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



<script type="text/javascript">WriteMainTitle("<% multilang(LANG_HELP_DEVICEINFO); %>", "help_devinfo");</script>
<div id="x_help_devinfo" class="x_main_content">
<div class="x_sub_title"><% multilang(LANG_HELP_DEVICEINFO); %></div>
<div class="x_form_area">
<div class="help_info">
<ul>
	<li>
		<p><% multilang(LANG_BASIC_INFO); %></p>
		<p><% multilang(LANG_HELP_DEVICEINFO_DESCRIPTION); %></p>
	</li>
	<li>
		<p><% multilang(LANG_WAN_SIDE_STATUS); %></p>
		<p><% multilang(LANG_HELP_WAN_SIDE_STATUS_DESCRIPTION); %></p>
	</li>
	<li>
		<p><% multilang(LANG_VOIP_PORT_STATUS); %></p>
		<p><% multilang(LANG_HELP_VOIP_PORT_STATUS_DESCRIPTION); %></p>
	</li>
</ul>
</div>
</div>
</div>

<script type="text/javascript">WriteMainTitle("<% multilang(LANG_HELP_WANSTATUS); %>", "help_wanstatus");</script>
<div id="x_help_wanstatus" class="x_main_content">
<div class="x_sub_title"><% multilang(LANG_HELP_WANSTATUS); %></div>
<div class="x_form_area">
<div class="help_info">
<ul>
	<li>
		<p>IPv4 <% multilang(LANG_CONNECT_STATUS); %></p>
		<p><% multilang(LANG_HELP_IPV4_CONNECT_STATUS_DESCRIPTION); %></p>
	</li>
	<li>
		<p>IPv6 <% multilang(LANG_CONNECT_STATUS); %></p>
		<p><% multilang(LANG_HELP_IPV6_CONNECT_STATUS_DESCRIPTION); %></p>
	</li>
	<li>
		<p><% multilang(LANG_ETHERNET_UPLINK); %> <% multilang(LANG_INTERFACE_STATUS); %></p>
		<p><% multilang(LANG_HELP_ETHERNET_UPLINK_INTERFACE_STATUS_DESCRIPTION); %></p>
	</li>
</ul>
</div>
</div>
</div>

<script type="text/javascript">WriteMainTitle("<% multilang(LANG_HELP_LANINFO); %>", "help_laninfo");</script>
<div id="x_help_laninfo" class="x_main_content">
<div class="x_sub_title"><% multilang(LANG_HELP_LANINFO); %></div>
<div class="x_form_area">
<div class="help_info">
<ul>
	<li>
		<p>WLAN <% multilang(LANG_INTERFACE_STATUS); %></p>
		<p><% multilang(LANG_HELP_WLAN_INTERFACE_STATUS_DESCRIPTION); %></p>
	</li>
	<li>
		<p><% multilang(LANG_ETHERNET); %> <% multilang(LANG_INTERFACE_STATUS); %></p>
		<p><% multilang(LANG_HELP_ETHERNET_INTERFACE_STATUS_DESCRIPTION); %></p>
	</li>
	<li>
		<p>USB <% multilang(LANG_INTERFACE_STATUS); %></p>
		<p><% multilang(LANG_HELP_USB_INTERFACE_STATUS_DESCRIPTION); %></p>
	</li>
	<li>
		<p>DHCP <% multilang(LANG_INFORNMATION); %></p>
		<p><% multilang(LANG_HELP_DHCP_INFORNMATION_DESCRIPTION); %></p>
	</li>
</ul>
</div>
</div>
</div>

<script type="text/javascript">WriteMainTitle("<% multilang(LANG_HELP_VOIP_INFORMATION); %>", "help_voipinfo");</script>
<div id="x_help_voipinfo" class="x_main_content">
<div class="x_sub_title"><% multilang(LANG_HELP_VOIP_INFORMATION); %></div>
<div class="x_form_area">
<div class="help_info">
<ul>
	<li>
		<p><% multilang(LANG_VOIP_REGISTER_INFORMATION); %></p>
		<p><% multilang(LANG_HELP_VOIP_REGISTER_INFORMATION_DESCRIPTION); %></p>
	</li>
	<li>
		<p><% multilang(LANG_PHONE_NUMBER); %></p>
		<p><% multilang(LANG_HELP_PHONE_NUMBER_DESCRIPTION); %></p>
	</li>
</ul>
</div>
</div>
</div>

<script type="text/javascript">WriteMainTitle("<% multilang(LANG_HELP_TR069INFO); %>", "help_tr069info");</script>
<div id="x_help_tr069info" class="x_main_content">
<div class="x_sub_title"><% multilang(LANG_HELP_TR069INFO); %></div>
<div class="x_form_area">
<div class="help_info">
	<p><% multilang(LANG_HELP_TR069INFO_DESCRIPTION); %></p>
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


