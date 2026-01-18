
<% cmccEnterpriseHtmlCommonHead();%>
<link rel="stylesheet" type="text/css" href="/style/firewall.css">
<style type="text/css">

</style>
<style type="text/css">

</style>

<script type="text/javascript">
//<![CDATA[

<% initProductInfo(); %>

var aryProtocol = ["ALL", "TCP", "UDP", "TCP/UDP", "ICMP"];

var FirewallCfg = {};

<%initFirewallCfg();%>

var prot_all = [1, 2, 4, 8];
var prot_string_all = ["IPv4oE", "PPPoE", "ARP", "IPv6oE"];
var port_filter_status = new Array();
<%initPagePortFilter();%>
var l2_limit_status = new Array();
<%initPageL2Limit();%>
</script>

<script>

Ont.CurMainMenu = "security";
Ont.CurSubMenu  = "firewall";

function WebInit()
{
	firewall_web_init();

	$("#btn_save").click(function(){
		firewall_web_submit();
	});
}


function firewall_web_submit()
{	
	$("#btn_save1").click(function() {
		$("#form1").submit();
	});
	$("#btn_save2").click(function() {
		$("#form2").submit();
	});
	$("#btn_save3").click(function() {
		$("#form3").submit();
	});
	$("#btn_save4").click(function() {
		$("#form4").submit();
	});
	$("#btn_save5").click(function() {
		$("#form5").submit();
	});
}

function p(s) {
    return s < 10 ? '0' + s: s;
}

var week = new Array("<% multilang(LANG_SUN); %>", "<% multilang(LANG_MON); %>", "<% multilang(LANG_TUE); %>", "<% multilang(LANG_WED); %>", "<% multilang(LANG_THU); %>", "<% multilang(LANG_FRI); %>", "<% multilang(LANG_SAT); %>");

var sch_table = new Array();
for(i=0; i<32; i++)
{
    sch_table[i] = new Array(); 
}
var time_table = new Array();
for(i=0; i<32; i++)
{
    time_table[i] = new Array(); 
}
var name_table = new Array();
<% initPage("flex_schedule"); %>
function skip () { this.blur(); }

function AddEntry(){
    document.getElementById('schedEntryInfo').style.display = 'block';
    document.getElementById('addSched').disabled=true;
}

function CancelEdit(){
    document.getElementById('schedEntryInfo').style.display = 'none';
    document.getElementById('addSched').disabled=false;
    document.getElementById("schedName").value="";
    document.getElementById("sched_mod").value="0";
    $("#sun").attr("checked", false);
	$("#mon").attr("checked", false);
	$("#tue").attr("checked", false);
	$("#wed").attr("checked", false);
	$("#thu").attr("checked", false);
	$("#fri").attr("checked", false);
	$("#sat").attr("checked", false);
	document.getElementById("startHour").value = "";
	document.getElementById("startMin").value ="";
	document.getElementById("endHour").value = "";
	document.getElementById("endMin").value = "";
}

function delClick(index)
{
	if ( !confirm('<% multilang(LANG_DO_YOU_REALLY_WANT_TO_DELETE_THE_SELECTED_ENTRY); %>') ) {
		return false;
	}
	
	document.actionForm.action.value=0;
	document.actionForm.idx.value=index;
	document.actionForm.submit();
	return true;
}

function editShedClick(index)
{
    for(var i=1; i<=7; i++)
    {
    	if(sch_table[index][i-1])
    	{
    		if(i == 1)
				$("#sun").attr("checked", true);
			if(i == 2)
				$("#mon").attr("checked", true);
			if(i == 3)
				$("#tue").attr("checked", true);
			if(i == 4)
				$("#wed").attr("checked", true);
			if(i == 5)
				$("#thu").attr("checked", true);
			if(i == 6)
				$("#fri").attr("checked", true);
			if(i == 7)
				$("#sat").attr("checked", true);
    	}
    }
	document.getElementById("startHour").value = time_table[index][0];
	document.getElementById("startMin").value = time_table[index][1];
	document.getElementById("endHour").value = time_table[index][2];
	document.getElementById("endMin").value = time_table[index][3];
	document.getElementById("schedName").value = name_table[index];
    document.getElementById("sched_mod").value = parseInt(index) +1 ;

    AddEntry();
    return true;
}

function addClick()
{
	if(document.getElementById('schedName').value == ""){
        alert("<% multilang(LANG_NAME_CANNOT_BE_EMPTY); %>");
        document.getElementById('schedName').focus();
        return false;
    }
    document.getElementById('name_sched').value = document.getElementById('schedName').value;

	var sch_time = 0;
   if($("#sun").prop("checked") == true)
   	sch_time += 1;
   if($("#mon").prop("checked") == true)
   	sch_time += 2;
   	if($("#tue").prop("checked") == true)
   	sch_time += 4;
	if($("#wed").prop("checked") == true)
   	sch_time += 8;
	if($("#thu").prop("checked") == true)
   	sch_time += 16;
   	if($("#fri").prop("checked") == true)
   	sch_time += 32;
	if($("#sat").prop("checked") == true)
   	sch_time += 64;

	document.getElementById('sch_time').value = sch_time;
  return true;
}

function getPortFilterCheckbox(index, prot){
	var id;
	var check ="";
	var ret="";
	id = "cb" + prot +"_" + port_filter_status[index].idx;
	for(var i = 0;i < prot_all.length; i++)
	{
		if(prot_string_all[i]==prot){
			if(port_filter_status[index].prot&prot_all[i]){
				check = "checked";	
				break;
			}
		}
	}

	ret = '<input id="'+id+'" name="'+id+'" type="checkbox" '+check+'>'+prot+'';
	return ret;
}
function showPortFilterTable()
{
	var num = port_filter_status.length;
	var table = "";

	table += '<table id="PortFilterTable" class="x_table">\n'
	table += '<tr>\n'
	table += '<th ><% multilang(LANG_INTERFACES); %></td>\n'
	table += '<th  colspan="4"><% multilang(LANG_PROTOCOL); %></td>\n'
	table += '</tr>\n'
	table += '</table>\n'
	
	$("#PortFilterTableContainer").html(table);

	if (num!=0) {
		for (var i=0; i<num; i++) {
			if (port_filter_status[i].name == "SSID_DISABLE") {
				continue;
			}
			var row = $("#PortFilterTable").get(0).insertRow($("#PortFilterTable").get(0).rows.length);
			row.insertCell(row.cells.length).innerHTML = port_filter_status[i].name;
			row.insertCell(row.cells.length).innerHTML = getPortFilterCheckbox(i, "IPv4oE");
			row.insertCell(row.cells.length).innerHTML = getPortFilterCheckbox(i, "PPPoE");
			row.insertCell(row.cells.length).innerHTML = getPortFilterCheckbox(i, "ARP");
			row.insertCell(row.cells.length).innerHTML = getPortFilterCheckbox(i, "IPv6oE");

		}
	}
	else {
	}
}

function getLimitInput(index, prot){
	var id;
	var ret="";
	id = prot +"_" + l2_limit_status[index].idx;
	if(prot=="DHCP")
		ret = '<input id="'+id+'" name="'+id+'" value="'+l2_limit_status[index].dhcpLimit+'">';
	else if(prot=="ARP")	
		ret = '<input id="'+id+'" name="'+id+'" value="'+l2_limit_status[index].arpLimit+'">';
	else if(prot=="IGMP")	
		ret = '<input id="'+id+'" name="'+id+'" value="'+l2_limit_status[index].igmpLimit+'">';
	
	console.log(ret);
	return ret;
}

function showL2LimitTable()
{
	var num = l2_limit_status.length;
	var table = "";

	table += '<table id="L2LimitTable" class="x_table">\n'
	table += '<tr>\n'
	table += '<th ><% multilang(LANG_INTERFACES); %></td>\n'
	table += '<th>DHCP <% multilang(LANG_PACKET); %></td>\n'
	table += '<th>ARP <% multilang(LANG_PACKET); %></td>\n'
	table += '<th>IGMP <% multilang(LANG_PACKET); %></td>\n'
	table += '</tr>\n'
	table += '</table>\n'
	
	$("#L2LimitTableContainer").html(table);

	if (num!=0) {
		for (var i=0; i<num; i++) {
			var row = $("#L2LimitTable").get(0).insertRow($("#L2LimitTable").get(0).rows.length);
			row.insertCell(row.cells.length).innerHTML = l2_limit_status[i].name;
			row.insertCell(row.cells.length).innerHTML = getLimitInput(i, "DHCP");
			row.insertCell(row.cells.length).innerHTML = getLimitInput(i, "ARP");
			row.insertCell(row.cells.length).innerHTML = getLimitInput(i, "IGMP");

		}
	}
	else {
	}
}


function firewall_web_init()
{
	if(Ont.CurLoginUser == 1)
	{
		$("#firewall_rule").hide();
		$("#packet_restrant").hide();
		$("#firewall_filter").hide();
		$("#firewall_limit").hide();
		//$("#firewall_time").hide();
	}
	else if(Ont.CurLoginUser == 2)
	{
		//$("#firewall_time_user").hide();
	}

	if (FirewallCfg.security_level < 0 || FirewallCfg.security_level > 2)
	{
		FirewallCfg.security_level = 0;
	}
	$("#filterLevel").get(0).selectedIndex = FirewallCfg.security_level;
/*
	if (1 == CurLoginUser  )
	{
		$("#attProtect").hide();
	}
*/
		
	$("#FirewallEn").attr("checked", (1 == FirewallCfg.FirewallEn) ? true : false);
	$("#dosEnble").attr("checked", (1 == FirewallCfg.dosEnble) ? true : false);
	$("#psdEnble").attr("checked", (1 == FirewallCfg.psdEnble) ? true : false);
	$("#ArpCheatEn").attr("checked", (1 == FirewallCfg.ArpCheatEn) ? true : false);
	$("#ArpfloodingEn").attr("checked", (1 == FirewallCfg.ArpfloodingEn) ? true : false);
	
	showPortFilterTable();
	showL2LimitTable();
}
//]]>
</script>

<script type="text/javascript">

$(function() {
	if (window.top.location.href == window.location.href)
	{
//		window.location.href = "/index.html";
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
	//$("#XForm").attr("action", "/boaform/admin/" + Ont.CurSubMenu + "_Form");

	setTimeout(function(){window.top.location.href = "logout.html";}, Ont.LogoutTimeout);
	
	$("#logout").click(function() {
		window.top.location.href = "logout.html";
	});
	
	$("#btn_cancel1").click(function() {
		onCancel();
	});
	$("#btn_cancel2").click(function() {
		onCancel();
	});
	$("#btn_cancel3").click(function() {
		onCancel();
	});
	$("#btn_cancel4").click(function() {
		onCancel();
	});
	$("#btn_cancel5").click(function() {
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
<blockquote>

<div id="header">
	<div id="logo"></div>
	<div id="header_info">
		<div id="dev_info"><% multilang(LANG_TERM_MODEL); %>：<span id="device_name"></span></div>
		<div id="user_info"><% multilang(LANG_WELCOME); %>，<span id="login_username">admin</span>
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
<!--<form id="XForm" name="XForm" method="post" action="">-->
<form id="form1" action="/boaform/formFirewall" method=POST name="level">
<input id="XWebPageName" name="XWebPageName" type="hidden" value="" />


<script type="text/javascript">WriteMainTitle("<% multilang(LANG_SECURITY_LEVEL); %>", "firewall_cfg");</script>
<div id="x_firewall_cfg" class="x_main_content">

<div class="x_sub_title"><% multilang(LANG_SECURITY_LEVEL); %></div>
<div class="x_form_area">

	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_FIREWALL_ENABLE); %>：</li>
		<li class="x_form_input">
			<input type="checkbox" id="FirewallEn" name="FirewallEn"/>
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_SECURITY_LEVEL); %>：</li>
		<li class="x_form_input">
			<select id="filterLevel" name="filterLevel" style="width:60px">
				<option value="0"><% multilang(LANG_LOW); %></option>
				<option value="1"><% multilang(LANG_MEDIUM); %></option>
				<option value="2"><% multilang(LANG_HIGH); %></option>
			</select>
		</li>
	</ul>

</div>
<div id="div_save" class="x_form_save">
	<input type="submit" id="btn_save1" class="btn_save" value="<% multilang(LANG_APPLY_CHANGES); %>" />
	<input type="button" id="btn_cancel1" class="btn_cancel" value="<% multilang(LANG_CANCEL); %>" />
	<input type="hidden" name="submit-url" value="/firewall.asp">
</div>
</div>
</form>

<form id="form2" action="/boaform/formDos" method=POST name="dos">
<script type="text/javascript">WriteMainTitle("<% multilang(LANG_ATTACK_PROTECT); %>", "attack_protect");</script>
<div id="x_attack_protect" class="x_main_content">

<div class="x_sub_title"><% multilang(LANG_FIREWALL); %></div>
<div class="x_form_area">

	<div id="attProtect">
		<div style="text-align: left;font-size: 15px;line-height: 30px;margin-left: 1px;font-weight:bold;"><% multilang(LANG_DOS); %></div>
		<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
			<li class="x_form_caption"><% multilang(LANG_DOS); %>：</li>
			<li class="x_form_input">
				<!--<input type="checkbox" name="dosEnble" id="dosEnble" <% checkWrite("is_dosEnble"); %> />-->
				<input type="checkbox" name="dosEnble" id="dosEnble" /> 
			</li>
		</ul>
		<br>
		<div style="text-align: left;font-size: 15px;line-height: 30px;margin-left: 1px;font-weight:bold;"><% multilang(LANG_ANTI_PORT_SCAN); %></div>
		<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
			<li class="x_form_caption"><% multilang(LANG_ANTI_PORT_SCAN); %>：</li>
			<li class="x_form_input">
				<input type="checkbox" name="psdEnble" id="psdEnble" /> 
			</li>
		</ul>
		<br>
		<div style="text-align: left;font-size: 15px;line-height: 30px;margin-left: 1px;font-weight:bold;"><% multilang(LANG_ANTI_ARP_SPOOFING); %></div>
		<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
			<li class="x_form_caption"><% multilang(LANG_ANTI_ARP_SPOOFING); %>：</li>
			<li class="x_form_input">
				<input type="checkbox" name="ArpCheatEn" id="ArpCheatEn" />
			</li>
		</ul>
		<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
			<li class="x_form_caption"><% multilang(LANG_ANTI_ARP_FLOODING); %>：</li>
			<li class="x_form_input">
				<input type="checkbox" name="ArpfloodingEn" id="ArpfloodingEn" />
			</li>
		</ul>
	</div>
	
</div>
<div id="div_save" class="x_form_save">
	<input type="submit" id="btn_save2" class="btn_save" value="<% multilang(LANG_APPLY_CHANGES); %>" />
	<input type="button" id="btn_cancel2" class="btn_cancel" value="<% multilang(LANG_CANCEL); %>" />
	<input type="hidden" name="submit-url" value="/firewall.asp">
</div>
</div>
</form>

<form id="form4" action=/boaform/admin/formPortFilterPort method=POST name="form_port">
<script type="text/javascript">WriteMainTitle("<% multilang(LANG_PROTOCOL_RULE_SETUP); %>", "firewall_filter");</script>
<div id="x_firewall_filter" class="x_main_content" onmouseup="timeMouseUp();">

<div class="x_sub_title"><% multilang(LANG_PROTOCOL_RULE_SETUP); %></div>
<div class="x_form_area">
	<div id="PortFilterTableContainer">
	</div>
</div>
<div id="div_save4" class="x_form_save">
	<input type="submit" id="btn_save4" class="btn_save" value="<% multilang(LANG_APPLY_CHANGES); %>" />
	<input type="button" id="btn_cancel4" class="btn_cancel" value="<% multilang(LANG_CANCEL); %>" />
	<input type="hidden" id="action" name="action" value="apply_multi">
	<input type="hidden" name="submit-url" value="/firewall.asp">
</div>
</div>	
</form>

<form id="form5" action=/boaform/admin/formL2Limit method=POST name="form_l2limit">
<script type="text/javascript">WriteMainTitle("<% multilang(LANG_CONTROL_PKT_LIMIT); %>", "firewall_limit");</script>
<div id="x_firewall_limit" class="x_main_content" onmouseup="timeMouseUp();">

<div class="x_sub_title"><% multilang(LANG_CONTROL_PKT_LIMIT); %></div>
<div class="x_form_area">
	<div id="L2LimitTableContainer">
	</div>
</div>
<div id="div_save5" class="x_form_save">
	<input type="submit" id="btn_save5" class="btn_save" value="<% multilang(LANG_APPLY_CHANGES); %>" />
	<input type="button" id="btn_cancel5" class="btn_cancel" value="<% multilang(LANG_CANCEL); %>" />
	<input type="hidden" id="action" name="action" value="apply_multi">
	<input type="hidden" name="submit-url" value="/firewall.asp">
</div>
</div>	
</form>

<form id="form3" action="/boaform/formSchedule" method=POST name="Schedule">
<script type="text/javascript">WriteMainTitle("<% multilang(LANG_FIREWALL_SCHEDULE_TIME); %>", "firewall_time_user");</script>
<div id="x_firewall_time_user" class="x_main_content">

<div class="x_sub_title"><% multilang(LANG_FIREWALL_SCHEDULE_TIME); %></div>
<div class="x_form_area">
	<div id="firewalltime">
		<div align="left">
		<div align="left">
			<table class="x_table"  id="sched_table">
				<tr>
					<th style="width: 20%"><% multilang(LANG_RULE_NAME); %></th>
					<th style="width: 62%"><% multilang(LANG_SCHEDULE_TIME); %></th>
					<th style="width: 9%" colspan="2" ><% multilang(LANG_RULE_ACTION); %></th>
				</tr>
				<% schedTableList(); %>
			</table>
		</div>
		<input type="button" class="btn_save" id="addSched" name="addSched" onClick="AddEntry()" value="<% multilang(LANG_ADD); %>">
		</div>
		<div id="schedEntryInfo" style="display:none">
		<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
			<li class="x_form_caption" style="font-weight: bold"><% multilang(LANG_ADD); %> <% multilang(LANG_SCHEDULE_RULE); %>:</li>
		</ul>
		<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
			<li class="x_form_caption"><% multilang(LANG_RULE_NAME); %>：</li>
			<li class="x_form_input">
			<input type='text' id='schedName' name='schedName' maxlength="63" style="width:160px" onkeypress="return OnKeyPress(event, X_INPUT_URL);" />
			</li>
		</ul>
		<div id="timeSelect" class="noselect data_vertical" onselectstart="return false">
		</div>
		<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
			<li class="x_form_caption"></li>
			<li>
					<td><% multilang(LANG_START_TIME); %></td>
					<td>
					<input name="startHour" id="startHour" type="text"  size="2" maxlength="2" /> :
					<input name="startMin" id="startMin" type="text"  size="2" maxlength="2" />
					</td>
			</li>
			<li>
					<td><% multilang(LANG_END_TIME); %></td>
					<td>
					<input name="endHour" id="endHour" type="text"  size="2" maxlength="2" /> :
					<input name="endMin" id="endMin" type="text"  size="2" maxlength="2" />
					</td>
			</li>
			<li class="x_form_caption"><% multilang(LANG_PERIOD); %>：</li>
			<li class="x_form_input">
			<input type="checkbox" id="sun" name="sun"/><% multilang(LANG_SUN); %>
			<input type="checkbox" id="mon" name="mon"/><% multilang(LANG_MON); %>
			<input type="checkbox" id="tue" name="tue"/><% multilang(LANG_TUE); %>
			<input type="checkbox" id="wed" name="wed"/><% multilang(LANG_WED); %>
			</li>
			<li class="x_form_caption"></li>
			<li class="x_form_input">
			<input type="checkbox" id="thu" name="thu"/><% multilang(LANG_THU); %>
			<input type="checkbox" id="fri" name="fri"/><% multilang(LANG_FRI); %>
			<input type="checkbox" id="sat" name="sat"/><% multilang(LANG_SAT); %>
			</li>
			<li class="x_form_caption"></li>
			<li>
			<input type="submit" class="btn_save" id="btn_save3" name="addschedule" onClick="return addClick()" value="<% multilang(LANG_APPLY_CHANGES); %>">
			<input type="button" class="btn_cancel" id="btn_cancel3" value="<% multilang(LANG_CANCEL); %>" />
			</li>
		</ul>
			<input type="hidden" id="name_sched" name="name_sched" value=0>
			<input type="hidden" id="sched_mod" name="sched_mod" value=0>
			<input type="hidden" id="sch_time" name="sch_time" value="">
			<input type="hidden" name="submit-url" value="/firewall.asp">
	</div>
	</div>
	<br>
</div>
</div>
</form>
<form action="/boaform/formSchedList" method="POST" name="actionForm">
<input type="hidden" name="redirect-url" value="/firewall.asp">
<input type="hidden" name="action">
<input type="hidden" name="idx">
</form>

<div style="clear:both;"></div>
<!-- test_end  -->
<br><br>
</body>

</html>
