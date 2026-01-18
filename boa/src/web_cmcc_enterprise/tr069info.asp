<% cmccEnterpriseHtmlCommonHead(); %>

<style type="text/css">

</style>

<script type="text/javascript">
Ont.CurMainMenu = "status";
Ont.CurSubMenu  = "tr069info";

<% initProductInfo(); %>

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
	var webdevicename=Ont.Webdevicename + "<% multilang(LANG_INTEGRATED_ENTERPRISE_GATEWAY); %>";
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
		<div id="dev_info"><% multilang(LANG_TERM_MODEL); %>：<span id="device_name">H10g<% multilang(LANG_INTEGRATED_ENTERPRISE_GATEWAY); %></span></div>
		<div id="user_info"><% multilang(LANG_WELCOME); %>，<span id="login_username">CMCCAdmin</span>
		<a href="#" id="logout">[<% multilang(LANG_EXIT); %>]</a>
		</div>
	</div>
</div>

<div id="menu">
<div id="main_menu">
</div>
</div>

<div id="container">

<div style="height: 700px;" id="nav">
	<div id="sub_menu"><ul>

</div>
</div>

<div style="height: 700px;" id="maincontent">

<div id="content">

<form id="XForm" name="XForm" method="post" action="/GponForm/tr069info_Form">
<input id="XWebPageName" name="XWebPageName" value="tr069info" type="hidden">


<script type="text/javascript">WriteMainTitle("<% multilang(LANG_CONNECTION_STATUS); %>", "remote_status");</script>
<div id="x_remote_status" class="x_main_content">
<div class="x_sub_title"><% multilang(LANG_CONNECTION_STATUS); %></div>
<br><br>
<table class="x_table" border="1" cellpadding="0" cellspacing="1" width="90%">
				<tr>
					<td class="x_td1" width="200"><b><% multilang(LANG_NAME); %></b></td>
					<td class="x_td1" width="450"><% multilang(LANG_STATUS); %></td>
				</tr>
				<tr>
					<td class="x_td2" width="200"><b><% multilang(LANG_ACTIVE_INFORM); %>:</b></td>
					<td class="x_td2" width="450"><% getInfo("tr069-Inform"); %></td>
				</tr>
				<tr>
					<td class="x_td2" width="200"><b><% multilang(LANG_ACCEPT_CONNECTION_REQUEST); %>:</b></td>
					<td class="x_td2" width="450"><% getInfo("tr069Connect"); %></td>
				</tr>
			</table>

</div>
</div>
<script type="text/javascript">WriteMainTitle("<% multilang(LANG_SERVICE_PROVISION_STATUS); %>", "tr069_info");</script>
<div style="display: none;" id="x_tr069_info" class="x_main_content">

<div class="x_sub_title"><% multilang(LANG_SERVICE_PROVISION_STATUS); %></div>
<div class="x_form_area">
	<table class="x_table" border="1" cellpadding="0" cellspacing="1" width="90%">
				<tr>
					<td class="x_td1" width="200"><b><% multilang(LANG_NAME); %></b></td>
					<td class="x_td1" width="450"><% multilang(LANG_STATUS); %></td>
				</tr>
				<tr>
					<td class="x_td2" width="200"><b><% multilang(LANG_SERVICE_PROVISION_STATUS); %></b></td>
					<td class="x_td2" width="450"><% getInfo("tr069Config"); %></td>
				</tr>
			</table>
</div>

</div>


<div id="div_save" class="x_form_save">
	<input style="display: none;" id="btn_save" class="btn_save" value="<% multilang(LANG_CONFIRM); %>" type="button">
	<input style="display: none;" id="btn_cancel" class="btn_cancel" value="<% multilang(LANG_CANCEL); %>" type="button">
</div>

</form>
<div style="clear:both;"></div>

</div> <!-- end of div[content] -->

</div>

</div>





</body></html>
