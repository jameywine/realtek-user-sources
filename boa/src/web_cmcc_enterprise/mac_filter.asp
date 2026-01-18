
<% cmccEnterpriseHtmlCommonHead(); %>

<style type="text/css">

</style>

<script type="text/javascript">
<% initProductInfo(); %>

var cgi = new Object();
var rules = new Array();
var port_filter_status = new Array();
with(rules){<% rteMacFilterList(); %>}
<% initPagePortFilter(); %>
</SCRIPT>

</script>

<script type="text/javascript">

Ont.CurMainMenu = "security";
Ont.CurSubMenu = "mac_filter";

function FreshPortFilterTable()
{
	var table = "";
	
	table += '<table id="PortFltBindTable" class="x_table">\n';
	table += '<tr>\n';
	table += '<th style="width: 20%;"><% multilang(LANG_FILTER_MODE); %></th>\n';
	table += '<th style="width: 20%;"><% multilang(LANG_INTERFACES); %></th>\n';
	table += '<th style="width: 30%;"><% multilang(LANG_SRC_MAC); %></th>\n';
	table += '<th style="width: 30%;"><% multilang(LANG_DST_MAC); %></th>\n';
	table += '</tr>\n';
	table += '</table>\n';

	$("#PortFltTableContainer").html(table);
	
	$.each(port_filter_status, function(mi, mv) {		
		var row = $("#PortFltBindTable").get(0).insertRow($("#PortFltBindTable").get(0).rows.length);
		var cmode = row.insertCell(0);
		var cport  = row.insertCell(1);
		var csmac  = row.insertCell(2);
		var cdmac  = row.insertCell(3);
				
		cmode.innerHTML = "<% multilang(LANG_BLACK_LIST); %>";
		cport.innerHTML = mv.name;
		csmac.innerHTML = mv.smac;
		cdmac.innerHTML = mv.dmac;
	});	

	$("#PortFltBindTable tbody tr:odd").addClass("x_td1"),
	$("#PortFltBindTable tbody tr:even").addClass("x_td2")
	
}

function FreshTable()
{
	var table = "";
	
	table += '<table id="MacFltBindTable" class="x_table">\n';
	table += '<tr>\n';
	table += '<th style="width: 20%;"><% multilang(LANG_FILTER_MODE); %></th>\n';
	table += '<th style="width: 40%;"><% multilang(LANG_MAC_ADDRESS); %></th>\n';
	table += '<th style="width: 20%;"><% multilang(LANG_SCHEDULE_RULE); %></th>\n';
	table += '<th style="width: 20%;"><% multilang(LANG_DELETE); %></th>\n';
	table += '</tr>\n';
	table += '</table>\n';

	$("#macfltlist").val("");
	$("#MacFltTableContainer").html(table);
	
	$.each(rules, function(mi, mv) {		
		var row = $("#MacFltBindTable").get(0).insertRow($("#MacFltBindTable").get(0).rows.length);
		var cmode = row.insertCell(0);
		var cmac  = row.insertCell(1);
		var cschedule  = row.insertCell(2);
		var cdel  = row.insertCell(3);
				
		if(mv.mode == 1)
			cmode.innerHTML = "<% multilang(LANG_WHITE_LIST); %>";
		else
			cmode.innerHTML = "<% multilang(LANG_BLACK_LIST); %>";
		cmac.innerHTML = mv.mac;
		cschedule.innerHTML = mv.Schedule;
		cdel.innerHTML = '<input type="button" value="<% multilang(LANG_DELETE); %>" onclick="DeleteMacFltBind(this);" />';		
	});	

	$("#MacFltBindTable tbody tr:odd").addClass("x_td1"),
	$("#MacFltBindTable tbody tr:even").addClass("x_td2")
	$("#macfltlist").val(JSON.stringify(rules));
	FreshPortFilterTable();
	RecalcHelpHeight();
}

function DeleteMacFltBind(r)
{
	var row = r.parentNode.parentNode.rowIndex;
	
	for (var i = row-1; i < cgi.Num; i++ )
	{
		rules[i] = rules[i+1];
	}
	rules.pop();
	FreshTable();
}

function HaveSameMac(mac)
{
	var flag = 0;
	$.each(rules, function(mi, mv) {
		if(mv.mac == mac)
		{
			flag = 1;			
			return false;
		}
	});
	
	if (flag)
	{
		return true;
	}
	return false;
}

function RepalceAll(str)
{
	while(str.indexOf("-")>0)
	{
		str=str.replace("-",":");
	}
	return str;
}

function AddMacFltBind()
{
	var obj = new Object();
	var macaddr;
	var MACADDR;
	if(cgi.Num>=32)
	{	
		alert('<% multilang(LANG_ERROR_URL_RULE_EXCEEDED); %>');
		return;
	}

	macaddr = $("#todmacadd").val().toLowerCase();
	MACADDR = RepalceAll(macaddr);
	if (macaddr.length > 18)
	{
		alert( '<% multilang(LANG_INPUT_MAC_ADDRESS_IS_NOT_COMPLETE_IT_SHOULD_BE_12_DIGITS_IN_HEX); %>');
		return;
	}
	else if (macaddr == '')
	{
		alert( '<% multilang(LANG_INPUT_MAC_ADDRESS_IS_NOT_COMPLETE_IT_SHOULD_BE_12_DIGITS_IN_HEX); %>');
		return;
	}
	
	if(HaveSameMac(MACADDR))
	{
		alert( '<% multilang(LANG_ENTRY_ALREADY_EXISTS); %>');
		return;	
	}
	
	if(isValidMacAddress(MACADDR) == false)
	{
		alert('<% multilang(LANG_INVALID_MAC_ADDRESS_IT_SHOULD_BE_IN_HEX_NUMBER_0_9_OR_A_F); %>');
		return;
	}

	obj.mac = MACADDR;
	obj.mode = parseInt($("#macentrymode").val());
	obj.Schedule = $("#schedList1").find("option:selected").text();
	obj.ScheduleIdex = parseInt($("#schedList1").val());
	rules.push(obj);
	FreshTable();
}

function changemode()
{	
	$("#macfltenable").attr("checked", (1 == cgi.macFilterEnble) ? true : false);
	$("#macfltmode").get(0).selectedIndex = cgi.macFilterMode;
}

function doConSel()
{
	if(cgi.Modeflag)
	{	
		if(!confirm("<% multilang(LANG_CONFIRM_URL_MODE_CHANGE); %>"))
		{
			if(parseInt($("#macfltmode").val())) 
			{
				$("#macfltmode").val(0);
				return ;
			}
			else  
			{
				$("#macfltmode").val(1);
				return;
			}
		}
		else
		{
			rules.splice(0,cgi.Num);
			FreshTable();		
		}
		
	}
	$("#macentrymode").empty();
	if(parseInt($("#macfltmode").val()))
	{
		$("#macentrymode").append('<option value="1">' + "<% multilang(LANG_WHITE_LIST); %>" + '</option>');
	}
	else
	{
		$("#macentrymode").append('<option value="0">' + "<% multilang(LANG_BLACK_LIST); %>" + '</option>');
	}
	
}

function macfilter_web_submit()
{
	$("#XForm").submit();
}

function WebInit()
{
	RecalcHelpHeight();
	changemode();
	FreshTable();
	doConSel();
	cgi.Modeflag = 1;

	$("#macfltmode").change(function(){
		doConSel();
	});	
	$("#macfltadd").click(function(){	
		AddMacFltBind();	
	});
	
	$("#btn_save").click(function(){
		macfilter_web_submit();
	});
	$("#btn_cancel").click(function(){
		reFresh();
	});
}

</script>

<script type="text/javascript">

$(function() {
	//if (window.top.location.href == window.location.href)
	//{
	//	window.location.href = "/index.html";
	//	return;
	//}
	$("#submit-url").ready(function(){
		$("#submit-url").val(window.location.href);
	});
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
	$("#XForm").attr("action", "/boaform/admin/" + Ont.CurSubMenu + "_Form");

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
	<div id="main_menu">
</div>
</div>

<div id="container">

<div id="nav">
	<div id="nav_header"></div>
	<div id="sub_menu"></div>
</div>

<div id="maincontent">

<div id="content">
<div id="errmessage" class="x_message"></div>
<form id="XForm" name="XForm" method="post">
<input id="XWebPageName" name="XWebPageName" value="mac_filter" type="hidden">


<script type="text/javascript">WriteMainTitle("<% multilang(LANG_MENU_SECURITY_MACFILTER); %>", "mac_filter");</script>
<div id="x_mac_filter" class="x_main_content">

<div class="x_sub_title"><% multilang(LANG_MAC_FILTER_SETUP); %></div>
<div class="x_form_area">

	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_ENABLE); %>：</li>
		<li class="x_form_input"><input id="macfltenable" name="macfltenable" type="checkbox"></li>
	</ul>
 	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_MAC_ADDRESS); %>：</li>
		<li class="x_form_input"><input id="todmacadd" style="width:160px" onkeypress="return OnKeyPress(event, X_INPUT_MAC);" type="text"></li>
	</ul>
   <ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_SCHEDULE_RULE); %>：</li>
		<li class="x_form_input">
  			<select id="schedList1" name="schedList1" style="width:130px;">
			<% schedList_select(); %>
			</select>
		</li>
	</ul>
  	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_FILTER_MODE); %>：</li>
		<li class="x_form_input"><select id="macentrymode" style="width:80px"><option value="0" selected="selected"><% multilang(LANG_BLACK_LIST); %></option></select></li>
	</ul>
  
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"></li>
		<li class="x_form_input"><input id="macfltadd" class="btn_save" style="width: 80px;" value="<% multilang(LANG_ADD); %>" type="button">
		<input id="macfltlist" name="macfltlist" value="[]" type="hidden"></li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_MAC_FILTER_DEFAULT_RULE); %>：</li>
		<li class="x_form_input"><select id="macfltmode" name="macfltmode" style="width:80px">
	        <option value="0" selected="selected"><% multilang(LANG_ALLOW); %></option>
	        <option value="1"><% multilang(LANG_DENY); %></option>
				</select></li>
	</ul>

<div id="MacFltTableContainer">
</div>


</div>

</div>


<div id="div_save" class="x_form_save">
	<input id="btn_save" class="btn_save" value="<% multilang(LANG_APPLY_CHANGES); %>" type="button">
	<input id="btn_cancel" class="btn_cancel" value="<% multilang(LANG_CANCEL); %>" type="button">
	<input id="submit-url" type="hidden" name="submit-url" value="">
</div>
	 <ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_MAC_FILTER_RULE); %>：</li>
	</ul>
	
<div id="PortFltTableContainer">
</div>

</form>
<div style="clear:both;"></div>

</div> <!-- end of div[content] -->

</div>
</div>
</div>





</body></html>
