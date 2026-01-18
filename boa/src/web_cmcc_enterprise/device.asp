
<% cmccEnterpriseHtmlCommonHead(); %>

<style type="text/css">

</style>

<script type="text/javascript">
Ont.CurMainMenu = "admin";
Ont.CurSubMenu  = "device";

var CfgInfo = {
	DownloadFlag	: 0, //1:ok, 2:failed, 0:nothing
	DownloadUrl		: ""
};

var USBInfo = {
	USBEnable			: 0,
	USBResotre			: 0,
	USBSave				: 0,
	USBList 			: []
};


<% initProductInfo(); %>

var ResetEnable=1;


function on_click_button(reset)
{
	document.forms["reset"].reset.value = reset;

	if ( !confirm("<% multilang(LANG_CONFIRM_EXECUTE_OPERATION); %>") ) {
		return false;
	}
	return true;
}
function WebInit()
{
	$("#btn_save").hide();
	$("#btn_cancel").hide();
	
	
}

function device_web_init()
{
	if(4 != Ont.CurLoginUser)
	{
		//$("#id_software_update").hide();
		//$("#x_id_software_update").hide();
		//$("#id_config_update").hide();
		//$("#x_id_config_update").hide();
	}
	
	//$("#id_usb_device_manage").hide();
	//$("#id_usb_recover").hide();
	if(1 == Ont.CurLoginUser)
	{
		$("#id_software_update").hide();
		$("#id_recovery").hide();
		$("#id_all_recovery").hide();
	}
	
}

function sendClicked()
{
        if($("#upimg").val() == "") {
                alert('<% multilang(LANG_FILE_NAME_CAN_NOT_BE_EMPTY); %>'); //Selected file cannot be empty!
                return false;
        }

        if (!confirm('<% multilang(LANG_PAGE_DESC_UPGRADE_CONFIRM); %>')) //Do you really want to upgrade the firmware?
                return false;
        else
                return document.forms["password"].submit();;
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
	device_web_init();
	initMainContent();

	$S("XWebPageName", Ont.CurSubMenu);
	$("#XForm").attr("action", "/boaform/admin/formReboot");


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
<div id="errmessage" class="x_message"></div>
<input id="XWebPageName" name="XWebPageName" value="device" type="hidden">



<input id="admin_action" name="admin_action" value="" type="hidden">

<script type="text/javascript">WriteMainTitle("<% multilang(LANG_DEVICCE_REBOOT); %>", "id_device_reboot");</script>
<div id="x_id_device_reboot" class="x_main_content">
<form id="reboot" name="reboot" action="/boaform/admin/formReboot" method="post">
<div class="x_sub_title"><% multilang(LANG_DEVICCE_REBOOT); %></div>
<div class="x_form_area">

	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_DEVICCE_REBOOT); %>：</li>
		<li class="x_form_input">
			<button class="btnsaveup" type="submit"><% multilang(LANG_DEVICCE_REBOOT); %></button>
					<input type="hidden" value="/device.asp" name="submit-url">
		</li>
	</ul>
	
</div>
</form>
</div>

<script type="text/javascript">WriteMainTitle("<% multilang(LANG_FIRMWARE_UPGRADE); %>", "id_software_update");</script>
<div style="display: none;" id="x_id_software_update" class="x_main_content">
<form action=/boaform/admin/formUpload method=POST enctype="multipart/form-data" name="password" id="password">
<div class="x_sub_title"><% multilang(LANG_FIRMWARE_UPGRADE); %></div>
<div class="x_form_area">

	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_UPLOAD_FILE_SELECT); %>:</li>
		<li class="x_form_input"><input id="upimg" name="binary" type="file"></li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_FIRMWARE_UPGRADE); %>:</li>
		<li class="x_form_input"><input id="btn_upimg" name="send" style="width: 80px;" value="<% multilang(LANG_UPGRADE); %>" type="button" onclick="return sendClicked()"></li>
	</ul>

</div>
</form>
</div>

<script type="text/javascript">WriteMainTitle("<% multilang(LANG_FACTORY_DEFAULT); %>", "id_recovery");</script>
<div style="display: none;" id="x_id_recovery" class="x_main_content">
<form id="reset" name="reset" action="/boaform/admin/formReboot" method="post">
<div class="x_sub_title"><% multilang(LANG_NORMAL_FACTORY_DEFAULT); %></div>
<div class="x_form_area">

	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_NORMAL_FACTORY_DEFAULT_DESCRIPTION); %>:</li>
		<li class="x_form_input">
			<input class="btnsaveup" type="submit" value="<% multilang(LANG_NORMAL_FACTORY_DEFAULT); %>" onClick="return on_click_button(0)">
		</li>
	</ul>

</div>

<div id="id_all_recovery">

<div class="x_sub_title"><% multilang(LANG_FULL_FACTORY_DEFAULT); %></div>
<div class="x_form_area">

	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_FULL_FACTORY_DEFAULT_DESCRIPTION); %>:</li>
		<li class="x_form_input">
			<input class="btnsaveup" type="submit" value="<% multilang(LANG_FULL_FACTORY_DEFAULT); %>" onClick="return on_click_button(4)">
		</li>
	</ul>
	
</div>
</div>
				<input type="hidden" value="/device.asp" name="submit-url">
				<input type="hidden" value="0" name="reset">
</form>
</div>


<div id="div_save" class="x_form_save">
	<input style="display: none;" id="btn_save" class="btn_save" value="<% multilang(LANG_APPLY_CHANGES); %>" type="button">
	<input style="display: none;" id="btn_cancel" class="btn_cancel" value="<% multilang(LANG_CANCEL); %>" type="button">
</div>

<div style="clear:both;"></div>

</div> <!-- end of div[content] -->

</div>

</div>





</body></html>
