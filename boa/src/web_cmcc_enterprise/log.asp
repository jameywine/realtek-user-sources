
<% cmccEnterpriseHtmlCommonHead(); %>
<link rel="stylesheet" type="text/css" href="/style/log.css">

<script type="text/javascript">
Ont.CurMainMenu = "admin";
Ont.CurSubMenu  = "log";

var LogInfo = {
	LogEnable	: 1,
};

var logtext = new Array;//log content

var addr = '<% getInfo("syslog-server-ip"); %>';
var port = <% getInfo("syslog-server-port"); %>;
function getLogPort()
{	
	if (isNaN(port) || port == 0)		
		port = 514; // default system log server port is 514	
	return port;
}

<% initProductInfo(); %>

function WebInit()
{
	
	if(1 == Ont.CurLoginUser)
	{
		$("#id_write_loglevel").hide();
		$("#x_id_write_loglevel").hide();
		$("#id_log").hide();
		$("#x_id_log").hide();
	}
	
	
	$("#btn_flush").click(function(){
		document.location.href = document.location.href;
	});
	
	$("#log_opened").click(function(){	
		if(!LogInfo.LogEnable)
		{
			$("#recordLevel").removeAttr("disabled");
			$("#dispLevel").removeAttr("disabled");
			$("#diag_action").val("cleanlog");//open log need clean all log if it forbid before now 
		}
		$("#log_enable").val("1");
		$("#form").submit();
	});
	
	$("#log_closed").click(function(){
		$("#log_enable").val("0");
		$("#form").submit();
	});
	
	$("#log_enable").val(LogInfo.LogEnable);
	
	if(LogInfo.LogEnable)
	{
		$("#display_log").append("<% multilang(LANG_LOG_DISPLAY); %>:");
		$("#log_opened").attr("checked","true");
	}
	else
	{
		$("#log_closed").attr("checked","true");
		$("#display_log").append("<% multilang(LANG_LOG_HIDE); %>");
		$("#recordLevel").attr("disabled","true");
		$("#dispLevel").attr("disabled","true");
		$("#btn_log_level").hide();
		$("#btn_flush").hide();
		$("#btn_log_create").attr("disabled","true");
		$("#btn_log_clean").attr("disabled","true");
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
function on_updatectrl() 
{
	with (document.forms[0]) {
		if (syslogEnable[0].checked) {
			recordLevel.disabled = true;
			dispLevel.disabled = true;
			sysMode.disabled = true;
			logAddr.disabled = true;			
			logPort.disabled = true;			
			logAddr.value = '';			
			logPort.value = '';
		} else {
			recordLevel.disabled = false;
			dispLevel.disabled = false;
			sysMode.disabled = false;
			logAddr.disabled = false;			
			logPort.disabled = false;			
			logAddr.value = addr;			
			logPort.value = getLogPort();
		}
		srvInfo.style.display = (sysMode.value & 2) ? "block" : "none";
	}
}
function on_change()
{
	on_updatectrl();
}
function on_submit_post()
{
	with (document.forms[0]) {
		if (syslogEnable[1].checked == true && sysMode.value & 2) 
		{			
			if (sji_checkvip(logAddr.value) == false) 
			{				
				logAddr.focus();				
				alert("<% multilang(LANG_SERVER_IP_ADDR); %>\"" + logAddr.value + "\" <% multilang(LANG_IP_ADDRESS_IS_INVALID); %>");				
				return;			
			}			
			if (sji_checkdigitrange(logPort.value, 1, 65535) == false) 
			{				
				logPort.focus();				
				alert("<% multilang(LANG_SERVER_UDP_PORT); %>\"" + logPort.value + "\" <% multilang(LANG_DESTINATION_PORT_INVALID); %>");				
				return;			
			}		
		}
		submit();
	}
}
function on_submit(act)
{
	with (document.forms[1]) {
		action.value = act;
		submit();
	}
}
function on_init()
{
	with (document.forms[1]) {
		logDisplay.innerHTML = "";
		<% writeLogWebHeader(); %>
		/* 
		if(!syslog){
			dispLevel.disabled = true;
			return;
		}*/
		for (var i = 0; i < rcs.length; i++) 
		logDisplay.innerHTML += rcs[i][0] + "&nbsp;" + rcs[i][2] + "\n";
	}
}
var rcs = new Array();
<% sysLogList(); %>
<% checkWrite("log-cap"); %>
</script>
</head>
<body id="x_root_body" onLoad="on_init();">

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
<form id="form1" action="/boaform/admin/formSysLogConfig" method="post">

<script type="text/javascript">WriteMainTitle("<% multilang(LANG_SETTING); %>", "id_write_loglevel");</script>
<div id="x_id_write_loglevel" class="x_main_content">

<input type="hidden" id="diag_action" name="diag_action" value="" />

<div class="x_sub_title"><% multilang(LANG_SETTING); %></div>
<div class="x_form_area">

	<ul class="x_form_line">
		<li class="x_form_caption"><% multilang(LANG_LOG_RECORD); %></li>
		<li class="x_form_input">
			<span><input name="syslogEnable" value="0" type="radio" onChange="on_change();" <% checkWrite("log-cap0"); %>/><% multilang(LANG_DISABLED); %></span>
			<span><input name="syslogEnable" value="1" type="radio" onChange="on_change();" <% checkWrite("log-cap1"); %>/><% multilang(LANG_ENABLED); %></span>
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_LOG_RECORD_LEVEL); %>：</li>
		<li class="x_form_input">
			<select id="recordLevel"  name="recordLevel">
				<% checkWrite("syslog-log"); %>
			</select>
		</li>
	</ul>
	<ul class="x_form_line">
		<li class="x_form_caption"><% multilang(LANG_LOG_DISPLAY_LEVEL); %>：</li>
		<li class="x_form_input">
			<select id="dispLevel" name="dispLevel">
			<% checkWrite("syslog-display"); %>
			</select>
		</li>
	</ul>
	<ul class="x_form_line">
		<li class="x_form_caption"><% multilang(LANG_LOG_METHOD); %></li>
		<li class="x_form_input">
			<select name="sysMode" size="1" onChange="if (this.selectedIndex == 0) { srvInfo.style.display = 'none'; } else { srvInfo.style.display = 'block'; }" style="width:120px ">						
			<% checkWrite("syslog-mode"); %>						
			</select>
		</li>
	</ul>
	<div id="srvInfo">
		<ul class="x_form_line">
			<li class="x_form_caption"><% multilang(LANG_SERVER_IP_ADDR); %></li>
			<li class="x_form_input">
				<input type="text" name="logAddr">
			</li>
			<li class="x_form_caption"><% multilang(LANG_SERVER_UDP_PORT); %></li>
			<li class="x_form_input">
				<input type="text" name="logPort">
			</li>
		</ul>
	</div>
	<div class="x_form_save">
		<input type="submit" id="btn_log_level" class="btn_save" onClick="on_submit_post()" value="<% multilang(LANG_APPLY_CHANGES); %>" />
		<input type="button" id="btn_flush" class="btn_cancel" value="<% multilang(LANG_CANCEL); %>" />
		<input type="hidden" name="submit-url" value="/log.asp">
	</div> 
</div>
</div>
<script>
	on_updatectrl();
</script>
</form>

<!--- view log--->
<form id="form2" action="/boaform/admin/formSysLog" method="post">
<script type="text/javascript">WriteMainTitle("<% multilang(LANG_LOG_LOOKUP); %>", "id_log");</script>
<div id="x_id_log" class="x_main_content">
<div class="x_sub_title"><% multilang(LANG_LOG_LOOKUP); %></div>
<div class="x_form_area">
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_text" id="display_log"></li>
	</ul>
	<!-- <ul class="X_LOG" onmouseover="$H('');" onmouseout="$H();">
		<li class="X_LOG_LI">
			<textarea class="X_LOG_TEXT" id="log_text" readonly="readonly" rows="16" cols="60"></textarea>
		</li>
	</ul>
	-->
	<tr>
		<td colspan="2"><textarea class="X_LOG_TEXT" id="logDisplay" name="logDisplay" style="WIDTH:453px;HEIGHT:521px;" wrap="hard" edit="OFF" readonly="readonly" wrap="OFF"></textarea>
		</td>
	</tr>
	<ul class="x_form_line">
		<li class="X_LOG_LI">
			<input type="button" id="btn_log_create" name="saverec" onClick="on_submit('saveLog');" value="<% multilang(LANG_LOG_CREATE); %>" />
			<input type="button" id="btn_log_clean" name="clrrec" onClick="on_submit('clr');" value="<% multilang(LANG_LOG_CLEAR); %>" />
		</li>
	</ul>
	<input type="hidden" id="action" name="action" value="none">
	<input type="hidden" name="submit-url" value="/log.asp">
</div>
</div>
</form>


<div style="clear:both;"></div>

</div> <!-- end of div[content] -->

</div>

</div>

</body>
<%addHttpNoCache();%>
</html>


