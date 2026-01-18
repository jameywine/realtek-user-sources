
<% cmccEnterpriseHtmlCommonHead(); %>
<style type="text/css">

</style>

<script type="text/javascript">

<% initProductInfo(); %>

 //upnp.enable ="1";

</script>

<script type="text/javascript">
//<![CDATA[

Ont.CurMainMenu = "application";
Ont.CurSubMenu  = "upnp";
 
function WebInit()
{
	//$("#daemon").attr("checked", (upnp.enable == "1")?true:false);	

	$("#btn_save").click(function(){
		$("#XForm").submit();
	});
	
	$("#btn_cancel").click(function(){
		reFresh();
	});
}


//]]>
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
	//$("#XForm").attr("action", "/GponForm/" + Ont.CurSubMenu + "_Form");
	$("#XForm").attr("action", "/boaform/admin/" +"formUpnp");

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

var cgi = new Object();
/********************************************************************
**          on document load
********************************************************************/
function proxySelection()
{
	if(document.upnp.daemon.checked)
	{
		document.upnp.ext_if.disabled = true;
	}
	else
	{
		document.upnp.ext_if.disabled = false;
	}
}

function checkChange(cb)
{
	if(cb.checked==true){
		cb.value = 1;
	}
	else{
		cb.value = 0;
	}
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
<div id="errmessage" class="x_message"></div>
<form id="XForm" name="XForm" method="post" action="">
<input id="XWebPageName" name="XWebPageName" type="hidden" value="" />


<script type="text/javascript">WriteMainTitle("UPNP <% multilang(LANG_CONFIGURATION); %>","upnp_cfg");</script>
<div id="x_upnp_cfg" class="x_main_content">

<div class="x_sub_title">UPNP <% multilang(LANG_CONFIGURATION); %></div>
<div class="x_form_area">

	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_ENABLE); %> UPNP：</li>
		<li class="x_form_input"><input id="daemon" name="daemon" type="checkbox" onChange="checkChange(this)" <% checkWrite("upnp_enable"); %>/> 
	</ul>

</div>
<div name="div_wanif" style="display:none;">
			<table border="0" cellpadding="0" cellspacing="0">
			  <tr>
			  	<td><% multilang(LANG_WAN_LIST); %>:&nbsp;</td>
				<td> <select name="ext_if"> <% if_wan_list("rtInternet"); %> </select> </td>
			  </tr>
			</table>
</div>
<br><br>
</div>


<div id="div_save" class="x_form_save">
	<input type="button" id="btn_save" class="btn_save"  value="<% multilang(LANG_APPLY_CHANGES); %>" />
	<input type="button" id="btn_cancel" class="btn_cancel" value="<% multilang(LANG_CANCEL); %>" />
	<input type="hidden" value="/upnp.asp" name="submit-url">
</div>

</form>
<div style="clear:both;"></div>

</div> <!-- end of div[content] -->

</div>

</div>

</body>
</html>


