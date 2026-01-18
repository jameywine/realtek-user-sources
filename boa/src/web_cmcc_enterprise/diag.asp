
<% cmccEnterpriseHtmlCommonHead(); %>

<link rel="stylesheet" type="text/css" href="/style/diag.css">

<script type="text/javascript">
Ont.CurMainMenu = "diagnosis";
Ont.CurSubMenu  = "diag";

var WanStatus = {
	WanList		: []
};

var PingInfo = {
	diag_state	: 0,
	diag_result	: ""
};

var TracertInfo = {
	diag_tracert_state	: 0,
	diag_tracert_result	: ""
};

var MonitorInfo = {
	monitorStatus	: 0,
	monitor_url		: ""
};

var InformInfo = {
	InformStatus : 0
};

var informInfo = new Array("<% multilang(LANG_UNINFORM); %>（<% multilang(LANG_ONU_BOOTUP); %>）","<% multilang(LANG_UNINFORM); %>（<% multilang(LANG_TR069_ACS_PARAMETER_NOT_SETUP); %>）","<% multilang(LANG_UNINFORM); %>（<% multilang(LANG_TR069_NO_DNS); %>）",
		"<% multilang(LANG_UNINFORM); %>（<% multilang(LANG_TR069_DNS_RESOLVE_FAIL); %>）","<% multilang(LANG_UNINFORM); %>（<% multilang(LANG_TR069_NO_WAN); %>）","<% multilang(LANG_UNINFORM); %>（<% multilang(LANG_TR069_WAN_NOT_EFFECT); %>）",
		"<% multilang(LANG_INFORM_INTERRUPT); %>","<% multilang(LANG_INFORM_NO_RESPONSE); %>", "<% multilang(LANG_INFORM_SUCCESS); %>");

var wan_online = 0;

<% initProductInfo(); %>
<% listWanStatus(); %>

 MonitorInfo.monitor_url="";

 MonitorInfo.monitorStatus = "0";

<% dumpPingRes(); %>

TracertInfo.diag_tracert_state  = 0;
TracertInfo.diag_tracert_result = "";

InformInfo.InformStatus = 5;
InformInfo.connectStatus = 0;
InformInfo.ResultStatus = 99;


function WebInit()
{
	$("#btn_save").hide();
	$("#btn_cancel").hide();
	$("#div_result").hide();
	$("#div_result_tracert").hide();
	$("#id_diag").hide();
	
	$("#wan_conlist").change(function(){
		WanChange();
	});
	
	$("#btn_start").click(function(){
		StartPing();
	});
		
	$("#btn_trstart").click(function(){
		StartTrace();
	});
	
	$("#btn_trshow").click(function(){
		ShowTrace(); 
	});
	
	$("#btn_manual").click(function(){
		$("#diag_action").val("manual");
		$("#XForm").submit();
	});

	SetWan();
	if (0 == wan_online)
	{
		$("#dest_host").attr("disabled", "true");
		$("#dest_host_tracert").attr("disabled", "true");
		$("#ping").attr("disabled", "true");
		$("#tracert").attr("disabled", "true");
		$("#bstart").attr("disabled", "true");
		$("#bshow").attr("disabled", "true");
		$("#trbstart").attr("disabled", "true");
		$("#trbshow").attr("disabled", "true");
		return;
	}
	
	$("#informstatus").append(informInfo[InformInfo.InformStatus]);
	
	diag_web_ping_init();
	diag_web_tracert_init()
	diag_web_monitor_init();
	
	//doing diag, need flush web
	if (1 == PingInfo.diag_state || 1 == TracertInfo.diag_tracert_state)
	{
		setTimeout(function(){window.location.href = window.location.href;}, 5000);
	}
}

function SetWan()
{
	$.each(WanStatus.WanList, function(wi, wv)
	{
		if(( (1 == wv.ipv4_state) || (1 == wv.ipv6_state) ) && (1 == wv.enable) && (0 == wv.bridge))
		{
			var TR = ""
			TR = '<option value = "'+ wv.index +'">';
			TR += wv.name;
			TR += '</option>';
			$("#wan_conlist").append(TR);
			wan_online++;
		}
	});
	
	if (wan_online == 0)
	{
		var TR = ""
		$("#wan_conlist").append(TR);
	}
	WanChange();
}

function WanChange()
{
	var index;
	if (0 == wan_online)
	{
		return;
	}
	
	index = parseInt($("#wan_conlist").val());
	if( (1 == WanStatus.WanList[index].ipv4_state) && (1 != WanStatus.WanList[index].ipv6_state) )
	{
		// just ipv4
		$("#ipver").attr("disabled", true);
		$("#ipver").val(0);
	}
	else if( (1 == WanStatus.WanList[index].ipv6_state) && (1 != WanStatus.WanList[index].ipv4_state) )
	{
		// just ipv6
		$("#ipver").attr("disabled", true);
		$("#ipver").val(1);
	}
	else
	{
		$("#ipver").attr("disabled", false);
		$("#ipver").val(0);
	}
	$("#if_name").val(WanStatus.WanList[index].name);
	
}


function diag_web_ping_init()
{
	if (1 == PingInfo.diag_state)
	{
		$("#div_result").show();
		$("#result").val(PingInfo.diag_result);
		$("#dest_host").attr("disabled", "true");
		$("#ping").attr("disabled", "true");
		$("#btn_start").attr("disabled", "true");
	}
	else if (2 == PingInfo.diag_state)
	{
		$("#div_result").show();
		$("#result").val(PingInfo.diag_result);
	}
}

function diag_web_tracert_init()
{
/*
	if (0 == TracertInfo.diag_tracert_state)
	{
		$("#btn_trshow").attr("disabled", "true");
	}
	else if (1 == TracertInfo.diag_tracert_state)
	{
		$("#div_result_tracert").show();
		$("#result_tracert").val(TracertInfo.diag_tracert_result);
		$("#dest_host_tracert").attr("disabled", "true");
		$("#tracert").attr("disabled", "true");
		$("#btn_trstart").attr("disabled", "true");
	}
	else if (2 == TracertInfo.diag_tracert_state)
	{
		$("#div_result_tracert").show();
		$("#result_tracert").val(TracertInfo.diag_tracert_result);
	}
	*/
}

function diag_web_monitor_init()
{
	$("#monitor_button").click(function(){
		close_monitor();
	});
	if(0 == MonitorInfo.monitorStatus)
	{
		$("#monitor_status").append("<% multilang(LANG_DISABLED); %>");
		$("#monitor_button").attr("disabled", "true");
	}
	else
	{
		$("#monitor_status").append("<% multilang(LANG_ENABLED); %>");
	}
	$("#monitor_url"). val(MonitorInfo.monitor_url); 
}

function StartPing()
{
	$("#diag_action").val("ping");
	$("#diag_ipver").val($("#ipver").val());
	$("#pingForm").submit();
}

function ShowPing()
{
	if (0 == PingInfo.diag_state)
	{
		alert("<% multilang(LANG_ERROR_PING_TEST_FIRST); %>");
		return;
	}
	$("#diag_action").val("show");
	$("#pingForm").submit();
}

function StartTrace()
{
/*
	if (!$("#tracert").get(0).checked) {
    {
		alert("请选择traceroute！");
		return;
	}
}
	$("#diag_action").val("tracert");
	$("#diag_ipver_tracert").val($("ipver_tracert").val());
	$("#XForm").submit();
	*/
}

function ShowTrace()
{
	if (0 == PingInfo.diag_tracert_state)
	{
		alert("<% multilang(LANG_ERROR_TRACEROUTE_TEST_FIRST); %>");
		return;
	}
	$("#diag_action").val("show");
	$("#XForm").submit();
}

function close_monitor()
{
	$("#diag_action").val("monitor");
	$("#XForm").submit();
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
	//$("#XForm").attr("action", "/GponForm/" + Ont.CurSubMenu + "_Form");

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


/*functions for tracert: start*/
function isValidUrlName(url)
{
	var i=0;
	var invalidArray = new Array();
	invalidArray[i++] = "www";
	invalidArray[i++] = "com";
	invalidArray[i++] = "org";
	invalidArray[i++] = "net";
	invalidArray[i++] = "edu";
	invalidArray[i++] = "www.";
	invalidArray[i++] = ".com";
	invalidArray[i++] = ".org";
	invalidArray[i++] = ".net";
	invalidArray[i++] = ".edu";
	for (i = 0; i < url.length; i++)
	{
		if (url.charAt(i) == '\\')
		{
			return false;
		}
	}
	if (url == "")
	{
		return false;
	}
	if (url.length < 3)
	{
		return false;
	}
	for(j=0; j< invalidArray.length; j++)
	{
		if (url == invalidArray[j])
		{
			return false;
		}
	}
	return true;
} 
function on_Apply(){
	if( !sji_checkvip(document.forms[1].target_addr.value) && !sji_checkhostname(document.forms[1].target_addr.value)
		&& !isIPv6(document.forms[1].target_addr.value) || !isValidUrlName(document.forms[1].target_addr.value)){
		alert("<% multilang(LANG_INVALID_DESTATION_ADDRESS); %>");
		document.forms[1].target_addr.value="";
		return false;
	}

	return true;
}
/*functions for tracert: end*/
function sendInform()
{
	window.tr69result.location.href = 'tr69diag.asp';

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

<script type="text/javascript">WriteMainTitle("<% multilang(LANG_PING_TEST); %>","id_ping_test");</script>
<div id="x_id_ping_test" class="x_main_content">
<form id="pingForm" name="formPingEnterprise" method="post" action="/boaform/admin/formPingEnterprise">
<input id="XWebPageName" name="XWebPageName" type="hidden" value="" />

<input type="hidden" id="diag_action" name="diag_action" value="" />

<div class="x_sub_title"><% multilang(LANG_PING_TEST); %></div>
<div class="x_form_area">

	<ul class="x_form_line" >
		<li class="x_form_caption"><% multilang(LANG_WAN_LIST); %>：</li>
		<li class="x_form_input" >
			<select id="wan_conlist" name="wan_conlist">
			</select>
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_INPUT_IP_OR_DOMAIN); %>：</li>
		<li class="x_form_input"><input name="dest_host" id="dest_host" type="text" size="30" value="" maxlength="30" onkeypress="return OnKeyPress(event, X_INPUT_URL);" /></li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_PING_TEST); %>：</li>
		<li class="x_form_input">
			<select name="ipver" id="ipver">
				<option value="0" selected="selected"><% multilang(LANG_IPV4_TEST); %></option>
				<option value="1"><% multilang(LANG_IPV6_TEST); %></option>
			</select>	
			
			<input type="hidden" name="submit-url" value="/diag.asp">
			<input type="hidden" id="diag_ipver" name="diag_ipver" value="" />			
			<input type="hidden" id="if_name" name="if_name" value="" />
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"></li>
		<li class="x_form_input">
			<input type="button" id="btn_start" class="btn_save" value="<% multilang(LANG_START_TEST); %>"/>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;
		</li>
	</ul>

<div id="div_result">
	<ul class="X_RESULT" onmouseover="$H('');" onmouseout="$H();">
		<li class="X_RESULT_LI">
			<textarea class="X_RESULT_TEXT" id="result" readonly="readonly" rows="16" cols="60"></textarea>
		</li>
	</ul>
</div>

</div>
</form>
</div>

<script type="text/javascript">WriteMainTitle("<% multilang(LANG_TRACEROUTE_TEST); %>","id_tracert_test");</script>
<div id="x_id_tracert_test" class="x_main_content">
<div class="x_sub_title"><% multilang(LANG_TRACEROUTE_TEST); %></div>
<form id="form2" action="/boaform/admin/formTracert" method="HEAD" target="tracertresult">
<div class="x_form_area">

	<ul class="x_form_line" >
		<li class="x_form_caption"><% multilang(LANG_WAN_LIST); %>：</li>
		<li class="x_form_input" >
			<select id="wan_conlist_tracert" name="waninf">
			<% checkWrite("wan-interface-name"); %>
			</select>
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_INPUT_IP_OR_DOMAIN); %>：</li>
		<li class="x_form_input"><input name="target_addr" id="target_addr" type="text" size="30" value="" maxlength="30" onkeypress="return OnKeyPress(event, X_INPUT_URL);" /></li>
	</ul>
	<div id="sta_save" class="x_form_save">
		<button class="btn_save" type="submit" onsubmit="return on_Apply();"><% multilang(LANG_START_TEST); %></button>
	</div>
	<div align="left"><br>
		<iframe align="left" id="tracertresult" name="tracertresult" src='' frameborder='0' width="600" height="400"></iframe>
	</div>
	<!-- <div align="left" style="padding-left:20px;"><br>
		<% dumpTraceInfo(); %>
	</div> -->
</div>
</form>
</div>

<script type="text/javascript">WriteMainTitle("<% multilang(LANG_INFORM_MANUAL); %>", "id_inform");</script>
<div id="x_id_inform" class="x_main_content">
<div class="x_sub_title"><% multilang(LANG_INFORM_MANUAL); %></div>
<div class="x_form_area">
	<form id="tr69diag" action="/boaform/admin/formTr069Diagnose" method="post" target="tmptr69">
	<blockquote>
		<div align="left" style="padding-left:20px;"><br>
			<div align="left"><b><% multilang(LANG_INFORM_MANUAL); %></b></div>
			<br><input class="btn_save" type="submit" class="button" value="<% multilang(LANG_INFORM); %>" onclick="sendInform()">
		</div>
		<div align="left"><br>
		<iframe align="left" id="tr69result" name="tr69result" src='' scrolling="no" frameborder='0' width='500' >
		</iframe>
		<iframe align="left" id="tmptr69" name="tmptr69" src='' style="display:none" scrolling="no" frameborder='0' width='500' >
		</iframe>
	</div>
	</blockquote>
	</form>
</div>
</div>

<script type="text/javascript">WriteMainTitle("<% multilang(LANG_INTELLIGENT_DIAG); %>", "id_diag");</script>
<div id="x_id_diag" class="x_main_content">
<form>
<div class="x_sub_title"><% multilang(LANG_INTELLIGENT_DIAG); %></div>
<div class="x_form_area">

<div id="monitor">

	<ul class="x_form_line" >
		<li class="x_form_caption"><% multilang(LANG_INTELLIGENT_DIAG_URL); %>: </li>
		<li class="x_form_input">
			<input id="monitor_url" type="text"  maxlength="128" size="30" disabled="true"/>
		</li>
	</ul>
	<ul class="x_form_line" >
		<li class="x_form_caption"><% multilang(LANG_CURRENT_STATUS); %>: </li>
		<li class="x_form_input">
			<span id="monitor_status"></span>
		</li>
	</ul>
	<table id="WlInfoBindTable" class="x_table1">
		<tr>
			<td><% multilang(LANG_INTELLIGENT_DIAG_CLICK_DISABLE_INFORM_TO_STOP); %></td> 
		</tr>
	</table>
	<ul class="x_form_line" >
		<li class="x_form_caption"><% multilang(LANG_INTELLIGENT_DIAG_DISABLE); %>: </li>
		<li class="x_form_input">
			<input type="button"  id="monitor_button" value="<% multilang(LANG_DISABLE_INFORM); %>"/>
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


