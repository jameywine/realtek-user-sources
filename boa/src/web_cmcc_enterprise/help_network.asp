
<% cmccEnterpriseHtmlCommonHead();%>
<style type="text/css">
</style>

<script type="text/javascript">
Ont.CurMainMenu = "help";
Ont.CurSubMenu  = "help_network";

<% initProductInfo(); %>

function WebInit()
{
	$("#btn_save").hide();
	$("#btn_cancel").hide();
	if (Ont.CurLoginUser==1)
	{
		$("#x_help_wan").hide();
	}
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



<script type="text/javascript">WriteMainTitle("<% multilang(LANG_HELP_NETWORK_WAN); %>", "help_wan");</script>
<div id="x_help_wan" class="x_main_content">
<div class="x_sub_title"><% multilang(LANG_HELP_NETWORK_WAN); %></div>
<div class="x_form_area">
<div class="help_info">
<p>Internet <% multilang(LANG_CONNECTION); %></p>
<ul>
	<li>
		<p><% multilang(LANG_HELP_INTERNET_CONNECTION_DESCRIPTION1); %></p>
	</li>
	<li>
		<p><% multilang(LANG_HELP_INTERNET_CONNECTION_DESCRIPTION2); %></p>
	</li>
	<li>
		<p><% multilang(LANG_HELP_INTERNET_CONNECTION_DESCRIPTION3); %></p>
	</li>
	<li>
		<p><% multilang(LANG_HELP_INTERNET_CONNECTION_DESCRIPTION4); %></p>
	</li>
	<li>
		<p><% multilang(LANG_HELP_INTERNET_CONNECTION_DESCRIPTION5); %></p>
	</li>
	<li>
		<p><% multilang(LANG_HELP_INTERNET_CONNECTION_DESCRIPTION6); %></p>
	</li>
	<li>
		<p><% multilang(LANG_HELP_INTERNET_CONNECTION_DESCRIPTION7); %></p>
	</li>
</ul>
</div>
</div>
</div>

<script type="text/javascript">WriteMainTitle("<% multilang(LANG_HELP_NETWORK_LAN); %>", "help_dhcp");</script>
<div id="x_help_dhcp" class="x_main_content">
<div class="x_sub_title"><% multilang(LANG_HELP_NETWORK_LAN); %></div>
<div class="x_form_area">
<div class="help_info">
<ul>
	<li>
		<p><% multilang(LANG_LAN_SETUP); %></p>
		<p><% multilang(LANG_HELP_LAN_SETUP_DESCRIPTION); %></p>
	</li>
	<li>
		<p><% multilang(LANG_RESERVED_IP_ADDRESS); %></p>
		<p><% multilang(LANG_HELP_RESERVED_IP_ADDRESS_DESCRIPTION); %></p>
	</li>
	<li>
		<p><% multilang(LANG_LAN_IPV6_SETUP); %></p>
		<p><% multilang(LANG_HELP_LAN_IPV6_SETUP_DESCRIPTION); %></p>
	</li>
	<li>
		<p><% multilang(LANG_PUBLIC_PREFIX_CONFIG); %></p>
		<p><% multilang(LANG_HELP_PUBLIC_PREFIX_CONFIG_DESCRIPTION); %></p>
	</li>
</ul>
</div>
</div>
</div>

<script type="text/javascript">WriteMainTitle("<% multilang(LANG_HELP_NETWORK_WIFI); %>", "help_wifi");</script>
<div id="x_help_wifi" class="x_main_content">
<div class="x_sub_title"><% multilang(LANG_HELP_NETWORK_WIFI); %></div>
<div class="x_form_area">
<div class="help_info">
<ul>
	<li>
		<p><% multilang(LANG_WLAN_BASIC_SETUP); %></p>
		<p><% multilang(LANG_HELP_WLAN_BASIC_SETUP_DESCRIPTION); %></p>
	</li>
	<li>
		<p><% multilang(LANG_WLAN_SECURITY); %></p>
		<p><% multilang(LANG_HELP_WLAN_SECURITY_DESCRIPTION); %></p>
	</li>
	<li>
		<p><% multilang(LANG_WLAN_ADVANCED); %></p>
		<p><% multilang(LANG_HELP_WLAN_ADVANCED_DESCRIPTION); %></p>
	</li>
	<li>
		<p><% multilang(LANG_WLAN_BRIDGE); %></p>
		<p><% multilang(LANG_HELP_WLAN_BRIDGE_DESCRIPTION); %></p>
	</li>
</ul>
</div>
</div>
</div>

<script type="text/javascript">WriteMainTitle("<% multilang(LANG_HELP_NETWORK_ROUTE); %>", "help_route");</script>
<div id="x_help_route" class="x_main_content">
<div class="x_sub_title"><% multilang(LANG_HELP_NETWORK_ROUTE); %></div>
<div class="x_form_area">
<div class="help_info">
<ul>
	<li>
		<p><% multilang(LANG_STATIC_ROUTE); %></p>
		<p><% multilang(LANG_HELP_STATIC_ROUTE_DESCRIPTION); %></p>
	</li>
	<li>
		<p><% multilang(LANG_IPV6_STATIC_ROUTE); %></p>
		<p><% multilang(LANG_HELP_IPV6_STATIC_ROUTE_DESCRIPTION1); %></p>
		<p><% multilang(LANG_HELP_IPV6_STATIC_ROUTE_DESCRIPTION2); %></p>
		<p><% multilang(LANG_HELP_IPV6_STATIC_ROUTE_DESCRIPTION3); %></p>
		<p><% multilang(LANG_HELP_IPV6_STATIC_ROUTE_DESCRIPTION4); %></p>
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


