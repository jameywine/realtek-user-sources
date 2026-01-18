
<% cmccEnterpriseHtmlCommonHead(); %>

<style type="text/css">

</style>

<script type="text/javascript">
<% initProductInfo(); %>

var cgi = new Object();
var rcs_in = new Array();
with(rcs_in){<% init_ip_filter_In(); %>}
var rcs_out = new Array();
with(rcs_out){<% init_ip_filter_Out(); %>}
cgi.Modeflag = 0;
var aryAction = ["<% multilang(LANG_WHITE_LIST); %>", "<% multilang(LANG_BLACK_LIST); %>"];
var aryProtocol = ["ALL", "TCP", "UDP", "TCP/UDP", "ICMP"];

</script>

<script type="text/javascript">

Ont.CurMainMenu = "security";
Ont.CurSubMenu = "ip_filter";

function FreshTable()
{
	var table = "";
	var outtable = "";

	table += '<table id="IpFltBindTable" class="x_table">\n';
	table += '<tr>\n';
	table += '<th style="width: 8%;"><% multilang(LANG_FILTER_MODE); %></th>\n';
	table += '<th style="width: 15%;"><% multilang(LANG_SRC_IP_START_ADDRESS); %>' + '<br>' + '~' + '<br>' + '<% multilang(LANG_SRC_IP_END_ADDRESS); %>' + '</th>\n';
	table += '<th style="width: 8%;"><% multilang(LANG_SRC_IP_START_PORT); %></th>\n';
	table += '<th style="width: 8%;"><% multilang(LANG_SRC_IP_END_PORT); %></th>\n';
	table += '<th style="width: 15%;"><% multilang(LANG_DST_IP_START_ADDRESS); %>' + '<br>' + '~' + '<br>' + '<% multilang(LANG_DST_IP_END_ADDRESS); %>' + '</th>\n';
	table += '<th style="width: 8%;"><% multilang(LANG_DST_IP_START_PORT); %></th>\n';
	table += '<th style="width: 8%;"><% multilang(LANG_DST_IP_END_PORT); %></th>\n';
	table += '<th style="width: 10%;"><% multilang(LANG_IP_PROTOCOL); %></th>\n';
	table += '<th style="width: 10%;"><% multilang(LANG_SCHEDULE_RULE); %></th>\n';
	table += '<th style="width: 18%;"><% multilang(LANG_DELETE); %></th>\n';
	table += '</tr>\n';
	table += '</table>\n';
	
	outtable += '<table id="Out_IpFltBindTable" class="x_table">\n';
	outtable += '<tr>\n';
	outtable += '<th style="width: 8%;"><% multilang(LANG_FILTER_MODE); %></th>\n';
	outtable += '<th style="width: 15%;"><% multilang(LANG_SRC_IP_START_ADDRESS); %>' + '<br>' + '~' + '<br>' + '<% multilang(LANG_SRC_IP_END_ADDRESS); %>' + '</th>\n';
	outtable += '<th style="width: 8%;"><% multilang(LANG_SRC_IP_START_PORT); %></th>\n';
	outtable += '<th style="width: 8%;"><% multilang(LANG_SRC_IP_END_PORT); %></th>\n';
	outtable += '<th style="width: 15%;"><% multilang(LANG_DST_IP_START_ADDRESS); %>' + '<br>' + '~' + '<br>' + '<% multilang(LANG_DST_IP_END_ADDRESS); %>' + '</th>\n';
	outtable += '<th style="width: 8%;"><% multilang(LANG_DST_IP_START_PORT); %></th>\n';
	outtable += '<th style="width: 8%;"><% multilang(LANG_DST_IP_END_PORT); %></th>\n';
	outtable += '<th style="width: 10%;"><% multilang(LANG_IP_PROTOCOL); %></th>\n';
	outtable += '<th style="width: 10%;"><% multilang(LANG_SCHEDULE_RULE); %></th>\n';
	outtable += '<th style="width: 18%;"><% multilang(LANG_DELETE); %></th>\n';
	outtable += '</tr>\n';
	outtable += '</table>\n';
	
	$("#ipfltlist").val("");
	$("#IpFltTableContainer").html(table);
	$("#Out_IpFltTableContainer").html(outtable);
	
	$.each(rcs_in, function(ii, iv) {
		var row = $("#IpFltBindTable").get(0).insertRow($("#IpFltBindTable").get(0).rows.length);
		row.insertCell(row.cells.length).innerHTML = aryAction[cgi.ipfilterInAction];
	
		table = iv.sipStart;
		if ("" != iv.sipStart)
		{
			table += '<br>~<br>';
		}
		if ("" != iv.sipEnd)
		{
			table += iv.sipEnd;
		}
		else
		{
			table += iv.sipStart;
		}
		row.insertCell(row.cells.length).innerHTML = table;
		row.insertCell(row.cells.length).innerHTML = iv.sportStart;
		row.insertCell(row.cells.length).innerHTML = iv.sportEnd;
		table = iv.dipStart;
		if ("" != iv.dipStart)
		{
			table += '<br>~<br>';
		}
		if ("" != iv.dipEnd)
		{
			table += iv.dipEnd ;
		}
		else
		{
			table += iv.dipStart ;
		}
		row.insertCell(row.cells.length).innerHTML = table;
		row.insertCell(row.cells.length).innerHTML = iv.dportStart;
		row.insertCell(row.cells.length).innerHTML = iv.dportEnd;
		row.insertCell(row.cells.length).innerHTML = aryProtocol[parseInt(iv.protoType)];
		row.insertCell(row.cells.length).innerHTML = iv.Schedule;
		row.insertCell(row.cells.length).innerHTML = '<input type="button" value="<% multilang(LANG_DELETE); %>" onclick="DeleteIpFltBind(this);" />';
	});
	$.each(rcs_out, function(ii, iv) {
		var row = $("#Out_IpFltBindTable").get(0).insertRow($("#Out_IpFltBindTable").get(0).rows.length);
		row.insertCell(row.cells.length).innerHTML = aryAction[cgi.ipfilterOutAction];
	
		outtable = iv.sipStart;
		if ("" != iv.sipStart)
		{
			outtable += '<br>~<br>';
		}
		if ("" != iv.sipEnd)
		{
			outtable += iv.sipEnd;
		}
		else
		{
			outtable += iv.sipStart;
		}
		row.insertCell(row.cells.length).innerHTML = outtable;
		row.insertCell(row.cells.length).innerHTML = iv.sportStart;
		row.insertCell(row.cells.length).innerHTML = iv.sportEnd;
		outtable = iv.dipStart;
		if ("" != iv.dipStart)
		{
			outtable += '<br>~<br>';
		}
		if ("" != iv.dipEnd)
		{
			outtable += iv.dipEnd ;
		}
		else
		{
			outtable += iv.dipStart ;
		}
		row.insertCell(row.cells.length).innerHTML = outtable;
		row.insertCell(row.cells.length).innerHTML = iv.dportStart;
		row.insertCell(row.cells.length).innerHTML = iv.dportEnd;
		row.insertCell(row.cells.length).innerHTML = aryProtocol[parseInt(iv.protoType)];
		row.insertCell(row.cells.length).innerHTML = iv.Schedule;
		row.insertCell(row.cells.length).innerHTML = '<input type="button" value="<% multilang(LANG_DELETE); %>" onclick="DeleteOutIpFltBind(this);" />';		
	});
	
	$("#ipfltlist_in").val(JSON.stringify(rcs_in));
	$("#ipfltlist_out").val(JSON.stringify(rcs_out));
	RecalcHelpHeight();
}


function DeleteIpFltBind(r)
{
	var row = r.parentNode.parentNode.rowIndex;
	for (var i = row-1; i < rcs_in.length; i++ )
	{
		rcs_in[i] = rcs_in[i+1];
	}
	rcs_in.pop();
	FreshTable();
}
function DeleteOutIpFltBind(r)
{	
	var row = r.parentNode.parentNode.rowIndex;
	for (var i = row-1; i < rcs_out.length; i++ )
	{
		rcs_out[i] = rcs_out[i+1];
	}
	rcs_out.pop();
	FreshTable();
}
function isEndGTEStart(EndIp, StartIp)
{
	var i;

	addrEnd = EndIp.split('.');
	addrStart = StartIp.split('.');
	for(i = 0; i < 4; i++)
	{
		E = parseInt(addrEnd[i]) + 1;
		S = parseInt(addrStart[i]) + 1;

		if(E < S)
			return false;
		else if(E == S)
			continue;
		else
			return true;
	}

	return true;
}

function HaveSameIpfilter(rcs, obj)
{
	var flag = 0;
	$.each(rcs, function(li, lv) {
		if (lv.sipStart == obj.sipStart
			&& lv.sipEnd == obj.sipEnd
			&& lv.sportStart == obj.sportStart
			&& lv.sportEnd == obj.sportEnd
			&& lv.dipStart == obj.dipStart
			&& lv.dipEnd == obj.dipEnd
			&& lv.dportStart == obj.dportStart
			&& lv.dportEnd == obj.dportEnd
			&& lv.protoType == obj.protoType
			&& lv.ScheduleIdex == obj.ScheduleIdex)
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

function AddOutIpFltBind()
{
	if((rcs_in.length + rcs_out.length)>=16)
	{
		alert('<% multilang(LANG_ERROR_URL_RULE_EXCEEDED_16); %>');
		return;
	}

	var obj = new Object();

	if(($("#out_srcipstart").val() == '' && $("#out_srcipend").val() != '') )
	{
		alert("<% multilang(LANG_SOURCE_IP_INVALID); %>");
		return;
	}
	
	if( ($("#out_dstipstart").val() == '' && $("#out_dstipend").val() != ''))
	{
		alert("<% multilang(LANG_DESTINATION_IP_INVALID); %>");
		return;
	}

	if ($("#out_srcportstart").val() < 0 || $("#out_srcportstart").val() > 65535 ||
	$("#out_srcportend").val() < 0 || $("#out_srcportend").val() > 65535 ||
	$("#out_dstportstart").val() < 0 || $("#out_dstportstart").val() > 65535 ||
	$("#out_dstportend").val() < 0 || $("#out_dstportend").val() > 65535 )
	{
		alert( '<% multilang(LANG_INVALID_PORT_NUMBER_YOU_SHOULD_SET_A_VALUE_BETWEEN_1_65535); %>');
		return;
	}
	else if (($("#out_srcipstart").val() != '' && !isValidIpv4Address($("#out_srcipstart").val())) || ($("#out_srcipend").val() != '' && !isValidIpv4Address($("#out_srcipend").val())) ||
	($("#out_dstipstart").val() != '' && !isValidIpv4Address($("#out_dstipstart").val())) || ($("#out_dstipend").val() != '' && !isValidIpv4Address($("#out_dstipend").val())))
	{
		alert( '<% multilang(LANG_INVALID_IPV4_ADDR); %>');
		return;
	}

	if(($("#out_srcipend").val() != '' && !isEndGTEStart($("#out_srcipend").val(), $("#out_srcipstart").val())) || ($("#out_dstipend").val() != '' && !isEndGTEStart($("#out_dstipend").val(), $("#out_dstipstart").val())))
	{
		alert( '<% multilang(LANG_START_IP_SHOULD_LESS_THAN_END_IP); %>');
		return;
	}

	if(($("#out_srcportend").val() != '' && parseInt($("#out_srcportstart").val()) > parseInt($("#out_srcportend").val())) || ($("#out_dstportend").val() != '' && parseInt($("#out_dstportstart").val()) > parseInt($("#out_dstportend").val())))
	{
		alert( '<% multilang(LANG_START_PORT_SHOULD_LESS_THAN_END_PORT); %>');
		return;
	}
	
	obj.mode = $("#out_ipentrymode").val();
	obj.sipStart = $("#out_srcipstart").val();
	obj.sipEnd = $("#out_srcipend").val();
	obj.sportStart = ($("#out_srcportstart").val() != '')?parseInt($("#out_srcportstart").val()):0;
	obj.sportEnd = ($("#out_srcportend").val() != '')?parseInt($("#out_srcportend").val()):0;
	obj.dipStart = $("#out_dstipstart").val();
	obj.dipEnd = $("#out_dstipend").val();
	obj.dportStart = ($("#out_dstportstart").val() != '')?parseInt($("#out_dstportstart").val()):0;
	obj.dportEnd = ($("#out_dstportend").val() != '')?parseInt($("#out_dstportend").val()):0;
	obj.protoType = parseInt($("#out_protocol").val());
	obj.Schedule = $("#out_schedList1").find("option:selected").text();
	obj.ScheduleIdex = parseInt($("#out_schedList1").val());
	if (HaveSameIpfilter(rcs_out, obj))
	{
		alert('<% multilang(LANG_ENTRY_ALREADY_EXISTS); %>');
		return;	
	}
	rcs_out.push(obj);
	FreshTable();
}

function AddIpFltBind()
{
	if((rcs_in.length + rcs_out.length)>=16)
	{
		alert('<% multilang(LANG_ERROR_URL_RULE_EXCEEDED_16); %>');
		return;
	}

	var obj = new Object();

	if(($("#srcipstart").val() == '' && $("#srcipend").val() != ''))
	{
		alert("<% multilang(LANG_SOURCE_IP_INVALID); %>");
		return;
	}
	
	if(($("#dstipstart").val() == '' && $("#dstipend").val() != ''))
	{
		alert("<% multilang(LANG_DESTINATION_IP_INVALID); %>");
		return;
	}

	if ($("#srcportstart").val() < 0 || $("#srcportstart").val() > 65535 ||
	$("#srcportend").val() < 0 || $("#srcportend").val() > 65535 ||
	$("#dstportstart").val() < 0 || $("#dstportstart").val() > 65535 ||
	$("#dstportend").val() < 0 || $("#dstportend").val() > 65535 )
	{
		alert( '<% multilang(LANG_INVALID_PORT_NUMBER_YOU_SHOULD_SET_A_VALUE_BETWEEN_1_65535); %>');
		return;
	}
	else if (($("#srcipstart").val() != '' && !isValidIpv4Address($("#srcipstart").val())) || ($("#srcipend").val() != '' && !isValidIpv4Address($("#srcipend").val())) ||
	($("#dstipstart").val() != '' && !isValidIpv4Address($("#dstipstart").val())) || ($("#dstipend").val() != '' && !isValidIpv4Address($("#dstipend").val())))
	{
		alert( '<% multilang(LANG_INVALID_IPV4_ADDR); %>');
		return;
	}

	if(($("#srcipend").val() != '' && !isEndGTEStart($("#srcipend").val(), $("#srcipstart").val())) || ($("#dstipend").val() != '' && !isEndGTEStart($("#dstipend").val(), $("#dstipstart").val())))
	{
		alert( '<% multilang(LANG_START_IP_SHOULD_LESS_THAN_END_IP); %>');
		return;
	}

	if(($("#srcportend").val() != '' && parseInt($("#srcportstart").val()) > parseInt($("#srcportend").val())) || ($("#dstportend").val() != '' && parseInt($("#dstportstart").val()) > parseInt($("#dstportend").val())))
	{
		alert( '<% multilang(LANG_START_PORT_SHOULD_LESS_THAN_END_PORT); %>');
		return;
	}
	
	obj.mode = $("#ipentrymode").val();
	obj.sipStart = $("#srcipstart").val();
	obj.sipEnd = $("#srcipend").val();
	obj.sportStart = ($("#srcportstart").val() != '')?parseInt($("#srcportstart").val()):0;
	obj.sportEnd = ($("#srcportend").val() != '')?parseInt($("#srcportend").val()):0;
	obj.dipStart = $("#dstipstart").val();
	obj.dipEnd = $("#dstipend").val();
	obj.dportStart = ($("#dstportstart").val() != '')?parseInt($("#dstportstart").val()):0;
	obj.dportEnd = ($("#dstportend").val() != '')?parseInt($("#dstportend").val()):0;
	obj.protoType = parseInt($("#protocol").val());
	obj.Schedule = $("#schedList1").find("option:selected").text();
	obj.ScheduleIdex = parseInt($("#schedList1").val());
	
	if (HaveSameIpfilter(rcs_in, obj))
	{
		alert('<% multilang(LANG_ENTRY_ALREADY_EXISTS); %>');
		return;	
	}
	rcs_in.push(obj);
	FreshTable();
}

function setprotocol(pro_num)
{
	if(pro_num == 0 || pro_num == 4 || pro_num == 5)
	{
		$("#ipflt_port").hide();
		$("#srcportstart").val("");
		$("#srcportend").val("");
		$("#dstportstart").val("");
		$("#dstportend").val("");
		
		$("#out_ipflt_port").hide();
		$("#out_srcportstart").val("");
		$("#out_srcportend").val("");
		$("#out_dstportstart").val("");
		$("#out_dstportend").val("");
	}
	else
	{
		$("#ipflt_port").show();
		$("#out_ipflt_port").show();
	}
	RecalcHelpHeight();
}

function initmode()
{
	$("#ipfltenable").attr("checked", (1 == cgi.ipfilterInEnable) ? true : false);
	$("#ipfltmode").get(0).selectedIndex = cgi.ipfilterInAction;
	$("#out_ipfltenable").attr("checked", (1 == cgi.ipfilterOutEnable) ? true : false);
	$("#out_ipfltmode").get(0).selectedIndex = cgi.ipfilterOutAction;
}
function doConSel()
{
	if(cgi.Modeflag)
	{	
		if(!confirm("<% multilang(LANG_CONFIRM_URL_MODE_CHANGE); %>"))
		{
			if(parseInt($("#ipfltmode").val())) 
			{
				$("#ipfltmode").val(0);
				return ;
			}
			else  
			{
				$("#ipfltmode").val(1);
				cgi.ipfilterInAction = 1;
				return;
			}
		}
		else
		{
			rcs_in.splice(0,rcs_in.length);
			FreshTable();		
		}
		
	}
	cgi.ipfilterInAction = $("#ipfltmode").val();
	$("#ipentrymode").empty();
	if(parseInt($("#ipfltmode").val()))
	{
		$("#ipentrymode").append('<option value="1">' + "<% multilang(LANG_BLACK_LIST); %>" + '</option>');
	}
	else
	{
		$("#ipentrymode").append('<option value="0">' + "<% multilang(LANG_WHITE_LIST); %>" + '</option>');
	}
	
}
function doOutConSel()
{
	if(cgi.Modeflag)
	{	
		if(!confirm("<% multilang(LANG_CONFIRM_URL_MODE_CHANGE); %>"))
		{
			if(parseInt($("#out_ipfltmode").val())) 
			{
				$("#out_ipfltmode").val(0);
				return ;
			}
			else  
			{
				$("#out_ipfltmode").val(1);
				return;
			}
		}
		else
		{
			rcs_out.splice(0,rcs_out.length);
			FreshTable();		
		}
		
	}
	cgi.ipfilterOutAction=$("#out_ipfltmode").val();
	$("#out_ipentrymode").empty();
	if(parseInt($("#out_ipfltmode").val()))
	{
		$("#out_ipentrymode").append('<option value="1">' + "<% multilang(LANG_BLACK_LIST); %>" + '</option>');
	}
	else
	{
		$("#out_ipentrymode").append('<option value="0">' + "<% multilang(LANG_WHITE_LIST); %>" + '</option>');
	}
	
}

function ipfilter_web_submit()
{
	$("#XForm").submit();
}

function WebInit()
{
	setprotocol(0);
	initmode();
	FreshTable();
	doConSel();
	doOutConSel();
	cgi.Modeflag = 1;


	$("#ipfltmode").change(function(){
		doConSel();
	});	
	$("#protocol").click(function(){	
		setprotocol(this.value);
	});
	$("#ipfltadd").click(function(){	
		AddIpFltBind();
	});
	
	$("#out_protocol").click(function(){	
		setprotocol(this.value);
	});
	$("#out_ipfltmode").change(function(){
		doOutConSel();
	});	
	$("#out_ipfltadd").click(function(){	
		AddOutIpFltBind();
	});
	$("#btn_save").click(function(){
		ipfilter_web_submit();
	});
	$("#btn_cancel").click(function(){
		reFresh();
	});
}

</script>

<script type="text/javascript">

$(function() {
	if (window.top.location.href == window.location.href)
	{
		window.location.href = "/index.html";
		return;
	}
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
<input id="XWebPageName" name="XWebPageName" value="ip_filter" type="hidden">


<script type="text/javascript">WriteMainTitle("<% multilang(LANG_INCOMING_IP_FILTER); %>","ip_filter_in");</script>
<div id="x_ip_filter_in" class="x_main_content">

<div class="x_sub_title"><% multilang(LANG_INCOMING_IP_FILTER); %></div>
<div class="x_form_area">

	<ul class="x_form_line">
		<li class="x_form_caption"><% multilang(LANG_ENABLE); %>：</li>
		<li class="x_form_input">
			<input id="ipfltlist_in" name="ipfltlist_in" value="[]" type="hidden">
			<input id="ipfltlist_out" name="ipfltlist_out" value="[]" type="hidden">
			<input id="ipfltenable" name="ipfltenable" type="checkbox">
		</li>

	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_FILTER_MODE); %>：</li>
		<li class="x_form_input">
			<select id="ipentrymode" size="1">
			</select>
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_SRC_IP_START_ADDRESS); %>：</li>
		<li class="x_form_input"><input id="srcipstart" maxlength="15" style="width:120px" onkeypress="return OnKeyPress(event, X_INPUT_IP);" type="text"></li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_SRC_IP_END_ADDRESS); %>：</li>
		<li class="x_form_input"><input id="srcipend" maxlength="15" style="width:120px" onkeypress="return OnKeyPress(event, X_INPUT_IP);" type="text"></li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_DST_IP_START_ADDRESS); %>：</li>
		<li class="x_form_input"><input id="dstipstart" maxlength="15" style="width:120px" onkeypress="return OnKeyPress(event, X_INPUT_IP);" type="text"></li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_DST_IP_END_ADDRESS); %>：</li>
		<li class="x_form_input"><input id="dstipend" maxlength="15" style="width:120px" onkeypress="return OnKeyPress(event, X_INPUT_IP);" type="text"></li>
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
		<li class="x_form_caption"><% multilang(LANG_INCOMING_IP_FILTER_DEFAULT_POLICY); %>：</li>
		<li class="x_form_input"><select id="ipfltmode" name="ipfltmode" style="width:120px">
	        <option value="0" selected="selected"><% multilang(LANG_DENY); %></option>
	        <option value="1"><% multilang(LANG_ALLOW); %></option>
				</select></li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_IP_PROTOCOL); %>：</li>
		<li class="x_form_input">
			<select id="protocol" style="width:90px">
				<option value="0" selected="selected">ALL</option>
				<option value="1">TCP</option>
				<option value="2">UDP</option>
				<option value="3">TCP/UDP</option>
				<option value="4">ICMP</option>
			</select>
		</li>
	</ul>

<div id="ipflt_port" style="display: none;">

	<ul class="x_form_line">
		<li class="x_form_caption"><% multilang(LANG_SRC_IP_START_PORT); %>：</li>
		<li class="x_form_input"><input id="srcportstart" maxlength="5" style="width:90px" onkeypress="return OnKeyPress(event, X_INPUT_NUM);" type="text"></li>
	</ul>
	<ul class="x_form_line">
		<li class="x_form_caption"><% multilang(LANG_SRC_IP_END_PORT); %>：</li>
		<li class="x_form_input"><input id="srcportend" maxlength="5" style="width:90px" onkeypress="return OnKeyPress(event, X_INPUT_NUM);" type="text"></li>
	</ul>
	<ul class="x_form_line">
		<li class="x_form_caption"><% multilang(LANG_DST_IP_START_PORT); %>：</li>
		<li class="x_form_input"><input id="dstportstart" maxlength="5" style="width:90px" onkeypress="return OnKeyPress(event, X_INPUT_NUM);" type="text"></li>
	</ul>
	<ul class="x_form_line">
		<li class="x_form_caption"><% multilang(LANG_DST_IP_END_PORT); %>：</li>
		<li class="x_form_input"><input id="dstportend" maxlength="5" style="width:90px" onkeypress="return OnKeyPress(event, X_INPUT_NUM);" type="text"></li>
	</ul>

</div>

	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"></li>
		<li class="x_form_input"><input id="ipfltadd" class="btn_save" style="width: 80px;" value="<% multilang(LANG_ADD); %>" size="16" type="button"></li>
	</ul>


<div id="IpFltTableContainer">
</div>

</div>
</div>

<script type="text/javascript">WriteMainTitle("<% multilang(LANG_OUTGOING_IP_FILTER); %>","ip_filter_out");</script>
<div id="x_ip_filter_out" class="x_main_content">

<div class="x_sub_title"><% multilang(LANG_OUTGOING_IP_FILTER); %></div>
<div class="x_form_area">


	<ul class="x_form_line">
		<li class="x_form_caption"><% multilang(LANG_ENABLE); %>：</li>
		<li class="x_form_input">
			<input id="out_ipfltlist" name="out_ipfltlist" type="hidden">
			<input id="out_ipfltenable" name="out_ipfltenable" type="checkbox">
		</li>

	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_FILTER_MODE); %>：</li>
		<li class="x_form_input">
			<select id="out_ipentrymode" size="1">
				<option value="0" selected="selected"><% multilang(LANG_BLACK_LIST); %></option>
			</select>
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_SRC_IP_START_ADDRESS); %>：</li>
		<li class="x_form_input"><input id="out_srcipstart" maxlength="15" style="width:120px" onkeypress="return OnKeyPress(event, X_INPUT_IP);" type="text"></li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_SRC_IP_END_ADDRESS); %>：</li>
		<li class="x_form_input"><input id="out_srcipend" maxlength="15" style="width:120px" onkeypress="return OnKeyPress(event, X_INPUT_IP);" type="text"></li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_DST_IP_START_ADDRESS); %>：</li>
		<li class="x_form_input"><input id="out_dstipstart" maxlength="15" style="width:120px" onkeypress="return OnKeyPress(event, X_INPUT_IP);" type="text"></li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_DST_IP_END_ADDRESS); %>：</li>
		<li class="x_form_input"><input id="out_dstipend" maxlength="15" style="width:120px" onkeypress="return OnKeyPress(event, X_INPUT_IP);" type="text"></li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_SCHEDULE_RULE); %>：</li>
		<li class="x_form_input">
  			<select id="out_schedList1" name="out_schedList1" style="width:130px;">
			<% schedList_select(); %>
			</select>
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_OUTGOING_IP_FILTER_DEFAULT_POLICY); %>：</li>
		<li class="x_form_input">
			<select id="out_ipfltmode" name="out_ipfltmode" style="width:120px">
				<option value="0" selected="selected"><% multilang(LANG_DENY); %></option>
				<option value="1"><% multilang(LANG_ALLOW); %></option>
			</select>
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_IP_PROTOCOL); %>：</li>
		<li class="x_form_input">
			<select id="out_protocol" style="width:90px">
				<option value="0" selected="selected">ALL</option>
				<option value="1">TCP</option>
				<option value="2">UDP</option>
				<option value="3">TCP/UDP</option>
				<option value="4">ICMP</option>
			</select>
		</li>
	</ul>

<div id="out_ipflt_port" style="display: none;">

	<ul class="x_form_line">
		<li class="x_form_caption"><% multilang(LANG_SRC_IP_START_PORT); %>：</li>
		<li class="x_form_input"><input id="out_srcportstart" maxlength="5" style="width:90px" onkeypress="return OnKeyPress(event, X_INPUT_NUM);" type="text"></li>
	</ul>
	<ul class="x_form_line">
		<li class="x_form_caption"><% multilang(LANG_SRC_IP_END_PORT); %>：</li>
		<li class="x_form_input"><input id="out_srcportend" maxlength="5" style="width:90px" onkeypress="return OnKeyPress(event, X_INPUT_NUM);" type="text"></li>
	</ul>
	<ul class="x_form_line">
		<li class="x_form_caption"><% multilang(LANG_DST_IP_START_PORT); %>：</li>
		<li class="x_form_input"><input id="out_dstportstart" maxlength="5" style="width:90px" onkeypress="return OnKeyPress(event, X_INPUT_NUM);" type="text"></li>
	</ul>
	<ul class="x_form_line">
		<li class="x_form_caption"><% multilang(LANG_DST_IP_END_PORT); %>：</li>
		<li class="x_form_input"><input id="out_dstportend" maxlength="5" style="width:90px" onkeypress="return OnKeyPress(event, X_INPUT_NUM);" type="text"></li>
	</ul>

</div>

	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"></li>
		<li class="x_form_input"><input id="out_ipfltadd" class="btn_save" style="width: 80px;" value="<% multilang(LANG_ADD); %>" size="16" type="button"></li>
	</ul>


<div id="Out_IpFltTableContainer">
</div>
	

</div>
</div>


<div id="div_save" class="x_form_save">
	<input id="btn_save" class="btn_save" value="<% multilang(LANG_APPLY_CHANGES); %>" type="button">
	<input id="btn_cancel" class="btn_cancel" value="<% multilang(LANG_CANCEL); %>" type="button">
	<input id="submit-url" type="hidden" name="submit-url" value="">
</div>

</form>
<div style="clear:both;"></div>

</div> <!-- end of div[content] -->

</div>

</div>





</body></html>
