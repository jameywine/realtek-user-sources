
<% cmccEnterpriseHtmlCommonHead(); %>

<style type="text/css">

</style>


<script type="text/javascript">
Ont.CurMainMenu = "application";
Ont.CurSubMenu  = "nat";

<% initProductInfo(); %>

function checkChange(cb)
{
	if(cb.checked==true){
		cb.value = 1;
	}
	else{
		cb.value = 0;
	}
}

function checkChangedmz(cb)
{
	if(cb.checked==true){
		cb.value = 1;
	}
	else{
		cb.value = 0;
	}
	updateState();
	
}

var links = new Array();
with(links){<% listWanif("rt"); %>}

function skip () { this.blur(); }
function saveClick()
{
  if (document.getElementById("dmzcap").checked)
 	return true;

  if (!checkHostIP(document.getElementById("ip"), 1))
	return false;
	
	
  return true;
}

function updateState()
{
//  if (document.formDMZ.enabled.checked) {
  if (document.getElementById("dmzcap").checked) {
 	enableTextField(document.getElementById("ip"));
  }
  else {
 	disableTextField(document.getElementById("ip"));
  }
}

var protos = new Array("TCP/UDP", "TCP", "UDP");
var root = new Array( 
	new it_mlo("Domain Name Server",
		new Array(53, 53, 2)),
	
	new it_mlo("FTP Server",
		new Array(21, 21, 1)),
		
	new it_mlo("IPSEC", 
		new Array(500, 500, 2)), 
	
	new it_mlo("Mail POP3",
		new Array(110, 110, 1)),

	new it_mlo("Mail SMTP",
		new Array(25, 25, 1)),
	
	new it_mlo("PPTP",
		new Array(1723, 1723, 1)),
	
	new it_mlo("Real Player 8 Plus",
		new Array(7070, 7070, 2)),
	
	new it_mlo("Secure Shell Server",
		new Array(22, 22, 1)),

	new it_mlo("Secure Web Server HTTPS",
		new Array(443, 443, 1)),
	
	new it_mlo("SNMP",
		new Array(161, 161, 2)),

	new it_mlo("SNMP Trap",
		new Array(162, 162, 2)),
	
	new it_mlo("Telnet Server",   
		new Array(23, 23, 1)),
	
	new it_mlo("TFTP",   
		new Array(69, 69, 2)),
		
	new it_mlo("Web Server HTTP",
		new Array(80, 80, 1))
		);
		
var rcs = new Array();
with(rcs){<% virtualSvrList(); %>}

function on_chkclick(index)
{
	if(index < 0 || index >= rcs.length)
		return; 
	rcs[index].select = !rcs[index].select;
}

function Initvirtualserver()
{
	sji_docinit(document);
	
	for(var i = 0; i < root.length; i++)
	{
		document.getElementById("srvName").options.add(new Option(root[i].name, root[i].name));
	}
	
	if(lstrc.rows){while(lstrc.rows.length > 1) lstrc.deleteRow(1);}
	for(var i = 0; i < rcs.length; i++)
	{
		var row = lstrc.insertRow(i + 1);
		
		row.nowrap = true;
		row.vAlign = "top";
		row.align = "center";
		var cell = row.insertCell(0);
		cell.innerHTML = rcs[i].svrName;
		cell = row.insertCell(1);
		cell.innerHTML = rcs[i].wanStartPort;
		cell = row.insertCell(2);
		cell.innerHTML = rcs[i].wanEndPort;
		cell = row.insertCell(3);
		cell.innerHTML = protos[rcs[i].protoType];
		cell = row.insertCell(4);
		cell.innerHTML = rcs[i].lanPort;
		cell = row.insertCell(5);
		if(rcs[i].mappingType == 1)
			cell.innerHTML = rcs[i].lanPort;
		else cell.innerHTML = rcs[i].lanPort+(rcs[i].wanEndPort - rcs[i].wanStartPort);
		cell = row.insertCell(6);
		cell.innerHTML = rcs[i].serverIp;
		cell = row.insertCell(7);
		if(rcs[i].remotehost[0] == '0')
			cell.innerHTML = rcs[i].itfName;
		else
			cell.innerHTML = rcs[i].remotehost;
		cell = row.insertCell(8);
		cell.align = "center";
		cell.innerHTML = "<input type=\"checkbox\" name=\"rml"
				+ i + "\" value=\"ON\" onClick=\"on_chkclick(" + i + ");\">";
	}
}

/********************************************************************
**          on document submit
********************************************************************/
function on_submit_add() 
{
	console.log(document.forms['Vrtsrv']);
	console.log(document.forms['Vrtsrv'].radiosrv[1].checked);
	with ( document.forms['Vrtsrv'] ) 
	{
		if(document.forms['Vrtsrv'].radiosrv[1].checked == true && document.forms['Vrtsrv'].srvName.selectedIndex == 0)
		{
			document.forms['Vrtsrv'].srvName.focus();
			alert("<% multilang(LANG_CHOOSE_SERVICE); %>");
			return;
		}
		if(document.forms['Vrtsrv'].radiosrv[0].checked == true && sji_checkstrnor(document.forms['Vrtsrv'].cusSrvName.value, 1, 60) == false)
		{
			document.forms['Vrtsrv'].cusSrvName.focus();
			alert("<% multilang(LANG_SELF_DEFINED_SERVER); %>：" + document.forms['Vrtsrv'].cusSrvName.value + "<% multilang(LANG_INVALID_SERVER_STRING); %>");
			return;
		}

		if(document.forms['Vrtsrv'].remotehost.value.length > 0 && sji_checkvip(document.forms['Vrtsrv'].remotehost.value) == false)
		{
			document.forms['Vrtsrv'].remotehost.focus();
			alert("<% multilang(LANG_WAN_IP_ADDRESS); %>：" + document.forms['Vrtsrv'].remotehost.value + "<% multilang(LANG_IP_ADDRESS_IS_INVALID); %>");
			return;
		}

		if(sji_checkdigitrange(document.forms['Vrtsrv'].wanStartPort.value, 1, 65535) == false)
		{
			document.forms['Vrtsrv'].wanStartPort.focus();
			alert("<% multilang(LANG_START_PORT); %>：" + document.forms['Vrtsrv'].wanStartPort.value + "<% multilang(LANG_INVALID_PORT_NUMBER_YOU_SHOULD_SET_A_VALUE_BETWEEN_1_65535); %>");
			return;
		}
		if(sji_checkdigitrange(document.forms['Vrtsrv'].wanEndPort.value, parseInt(document.forms['Vrtsrv'].wanStartPort.value, 10), 65535) == false)
		{
			document.forms['Vrtsrv'].wanEndPort.focus();
			alert("<% multilang(LANG_END_PORT); %>：" + document.forms['Vrtsrv'].wanEndPort.value + "<% multilang(LANG_INVALID_PORT_NUMBER_YOU_SHOULD_SET_A_VALUE_BETWEEN_1_65535); %>");
			return;
		}
		if(sji_checkvip(serverIp.value) == false)
		{
			document.forms['Vrtsrv'].serverIp.focus();
			alert("<% multilang(LANG_LAN_IP_ADDRESS); %>：" + document.forms['Vrtsrv'].serverIp.value + "<% multilang(LANG_IP_ADDRESS_IS_INVALID); %>");
			return;
		}
		if((document.forms['Vrtsrv'].lanPort.value.length > 0)&&(sji_checkdigitrange(lanPort.value, 1, 65535) == false))
		{
			document.forms['Vrtsrv'].lanPort.value.focus();
			alert("<% multilang(LANG_SERVER_PORT); %>：" + lanPort.value + "<% multilang(LANG_INVALID_PORT_NUMBER_YOU_SHOULD_SET_A_VALUE_BETWEEN_1_65535); %>");
			return;
		}
	
		document.forms['Vrtsrv'].action.value = "add";
		document.forms['Vrtsrv'].submit();
		}
}

function on_submit_delete() 
{
	with ( document.forms['Vrtsrv'] ) 
	{
		document.forms['Vrtsrv'].bcdata.value = sji_encode(rcs, "select");
		document.forms['Vrtsrv'].action.value = "delete";
		document.forms['Vrtsrv'].submit();
	}
}

function on_mode()
{
	console.log(document.forms['Vrtsrv'] );
	with ( document.forms['Vrtsrv'] ) 
	{
		if (document.forms['Vrtsrv'].radiosrv[0].checked == true)
		{
			document.forms['Vrtsrv'].srvName.disabled = true;
		}
		else
		{
			document.forms['Vrtsrv'].srvName.disabled = false;
		}
		//reset_all();
		document.forms['Vrtsrv'].srvName.selectedIndex = 0;
	}
}

function on_change(index)
{
	if(index < 0 || index > root.length)return false;
	if(index == 0)
	{
		document.forms['Vrtsrv'].wanStartPort.value="";
		document.forms['Vrtsrv'].wanEndPort.value="";
		document.forms['Vrtsrv'].protoType.value="0";
		return;
	}
	index--;
	
	with ( document.forms['Vrtsrv'] ) 
	{
		document.forms['Vrtsrv'].wanStartPort.value = root[index].childs[0][0];
		document.forms['Vrtsrv'].wanEndPort.value = root[index].childs[0][1];
		document.forms['Vrtsrv'].protoType.value = root[index].childs[0][2];
		document.forms['Vrtsrv'].cusSrvName.value = root[index].name;
	}
}

function on_extif()
{
	if(document.forms['Vrtsrv'].ext_if=="" || document.forms['Vrtsrv'].ext_if=="0"){
		document.getElementById('div_Vrtsrv').style.display = 'none';
	}
	else{
		document.getElementById('div_Vrtsrv').style.display = 'block';
	}
}

function WebInit()
{
	$("#btn_save").hide();
	$("#btn_cancel").hide();

	InitAlg();
	InitDmz();
	Initvirtualserver();

}

function InitAlg()
{		
	with (document.forms[0]){
		<% init_alg_page(); %>
		document.getElementById("l2tp_algonoff").value=l2tp;
		document.getElementById("ipsec_algonoff").value=ipsec;
		document.getElementById("h323_algonoff").value=h323;
		document.getElementById("rtsp_algonoff").value=rtsp;
		document.getElementById("sip_algonoff").value=sip;
		document.getElementById("ftp_algonoff").value=ftp;
		document.getElementById("pptp_algonoff").value=pptp;
		if(l2tp){
			document.getElementById("l2tp_algonoff").checked=true;
		}
		else{
			document.getElementById("l2tp_algonoff").checked=false;
		}
		if(ipsec)
			document.getElementById("ipsec_algonoff").checked=true;
		else
			document.getElementById("ipsec_algonoff").checked=false;
		if(h323)
			document.getElementById("h323_algonoff").checked=true;
		else
			document.getElementById("h323_algonoff").checked=false;

		if(rtsp)
			document.getElementById("rtsp_algonoff").checked=true;
		else
			document.getElementById("rtsp_algonoff").checked=false;
		if(sip)
			document.getElementById("sip_algonoff").checked=true;
		else
			document.getElementById("sip_algonoff").checked=false;
		if(ftp)
			document.getElementById("ftp_algonoff").checked=true;
		else
			document.getElementById("ftp_algonoff").checked=false;
		if(pptp)
			document.getElementById("pptp_algonoff").checked=true;
		else
			document.getElementById("pptp_algonoff").checked=false;
	}
	
}

function InitDmz()
{
/*	for(var i = 0; i < links.length; i++)
	{
		document.getElementById("ifname").options.add(new Option(links[i].name, links[i].ifIndex));
	}
*/
}

function WanChange()
{
	if (wan_online <= 1)
	{
		return;
	}
	
	var idx = $("#dmz_wan").val();
	var idx2 = $("#nat_wan").val();
	
	if(DMZInfo.wan_list[idx].dmz_enable)
	{
		$("#dmzenable").attr("checked","true");
	}
	$("#dmzip").val(DMZInfo.wan_list[idx].dmz_ipaddr);
	
	$("#PortMappingTable").remove();
	InitTable(idx2);
}

function SaveDMZ()
{
	if (wan_online == 0)
	{
		alert("<% multilang(LANG_ERROR_NO_INTERNET_WAN); %>");
		return;
	}
	var dmzip = "0.0.0.0";
	if ($("#dmzenable").get(0).checked)
	{
		if(false == CheckIpaddr("dmzip"))
		{
			alert("<% multilang(LANG_INVALID_IPV4_ADDR); %>");
			return false;
		}

		dmzip = $("#dmzip").val();
		if (dmzip == "0.0.0.0")
		{
			alert("<% multilang(LANG_INVALID_IPV4_ADDR); %>");
			return false;
		}
		
		if (false == isValidIpv4Address(dmzip))
		{
			alert("<% multilang(LANG_INVALID_IPV4_ADDR); %>");
			return false;
		}
	}

	$("#nat_action").val("dmz");

	var dmzen = (true == $("#dmzenable").get(0).checked)?1:0;
	$("#nat_value").val($("#dmz_wan").val() + ":" + dmzen + ":" + dmzip);

	$("#XForm").submit();
}

function AddMapping()
{
	if (wan_online == 0)
	{
		alert("<% multilang(LANG_ERROR_NO_INTERNET_WAN); %>");
		return;
	}
	
	var idx= $("#nat_wan").val();
	var wan_port_start = $("#wanportstart").val();
	var wan_port_end = $("#wanportend").val();
	var lan_port = $("#lanport").val();	

	var lan_ip = $("#lanip").val();
	var protocol = $("#protocol").val();
	
	var rule_en = ($("#rule_enable").get(0).checked) ? 1 : 0;
	var wan_index = $("#nat_wan").val();

	if(NATInfo.wan_list[idx].mapping_list_count>=32)
	{
		alert('<% multilang(LANG_ERROR_URL_RULE_EXCEEDED); %>');
		return;
	}
	if (false == CheckPort("wanportstart") || 0 == wan_port_start)
	{
		alert("<% multilang(LANG_INVALID_PORT_NUMBER_YOU_SHOULD_SET_A_VALUE_BETWEEN_1_65535); %>");
		return false;
	}

	if (false == CheckPort("wanportend") || 0 == wan_port_end)
	{
		alert("<% multilang(LANG_INVALID_PORT_NUMBER_YOU_SHOULD_SET_A_VALUE_BETWEEN_1_65535); %>");
		return false;
	}

	if (parseInt(wan_port_start) > parseInt(wan_port_end))
	{
		alert("<% multilang(LANG_START_PORT_SHOULD_LESS_THAN_END_PORT); %>");
		return false;
	}

	if (false == CheckPort("lanport") || 0 == lan_port)
	{
		alert("<% multilang(LANG_INVALID_PORT_NUMBER_YOU_SHOULD_SET_A_VALUE_BETWEEN_1_65535); %>");
		return false;
	}	

	if (false == CheckIpaddr("lanip") || "0.0.0.0" == lan_ip)
	{
		alert("<% multilang(LANG_INVALID_IPV4_ADDR); %>");
		return false;
	}
	
	if(false == isSameSubnet(lan_ip, NATInfo.ip_addr, NATInfo.ip_mask))
	{
		alert("<% multilang(LANG_INVALID_IPV4_ADDR); %>");
		return false;
	}
	
	if(false == isLansubIP(lan_ip, NATInfo.ip_addr, NATInfo.ip_mask))
	{
		alert("<% multilang(LANG_INVALID_IPV4_ADDR); %>");
		return false;
	}

	for (var i = 0; i < NATInfo.wan_list[idx].mapping_list_count; i++)
	{
		var enable,proto,wanps, wanpe, lanp, lanip;
		var rule = NATInfo.wan_list[idx].mapping_list[i].split(":");
		enable = rule[0]; proto = rule[1];
		wanps = rule[2]; wanpe = rule[3];
		lanp = rule[4]; lanip = rule[5];

		if ((wan_port_start >= wanps && wan_port_start <= wanpe) || (wan_port_end >= wanps && wan_port_end <= wanpe))
		{
			alert("<% multilang(LANG_ERROR_RULE_WAN_PORT_OVERLAP); %> "+ parseInt(i+1));
			return false;
		}
		if ((wan_port_start==wanps)&&(wan_port_end==wanpe)&&(protocol==proto)&&(lan_ip==lanip)&&(lan_port==lanp))
		{
			alert("<% multilang(LANG_ENTRY_ALREADY_EXISTS); %> "+ parseInt(i+1));
			return false;
		}
	}

	$("#nat_action").val("add_portfwd");
	var value = wan_port_start;
	value += ":" + wan_port_end;
	value += ":" + lan_port;
	value += ":" + lan_ip;
	value += ":" + protocol;
	value += ":" + rule_en;
	value += ":" + wan_index;
	$("#nat_value").val(value);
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

	//$S("XWebPageName", Ont.CurSubMenu);
	//$("#XForm").attr("action", "/GponForm/" + Ont.CurSubMenu + "_Form");

	setTimeout(function(){window.top.location.href = "logout.html";}, Ont.LogoutTimeout);
	
	$("#logout").click(function() {
		window.top.location.href = "logout.html";
	});
	
	$("#btn_cancel").click(function() {
		onCancel();
	});
/*	$("#btn_save1").click(function() {
		$("#algof").submit();
	});
*/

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
<!--<form id="XForm" name="XForm" method="post" action="">
<input id="XWebPageName" name="XWebPageName" type="hidden" value="" /> 

<input type="hidden" id="nat_action" name="nat_action" value="" />
<input type="hidden" id="nat_value" name="nat_value" value="" /> -->


<form action=/boaform/formALGOnOff method=POST name="algof" id="algof">
<script type="text/javascript">WriteMainTitle("<% multilang(LANG_ALG_SETUP); %>", "alg_status");</script>
<div id="x_alg_status" class="x_main_content">

<div class="x_sub_title"><% multilang(LANG_ALG_SETUP); %></div>
<div class="x_form_area">

	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();" >
        <li class="x_form_caption">
          <input id="ftp_algonoff" name="ftp_algonoff" type="checkbox" onChange="checkChange(this)"/><% multilang(LANG_ENABLE); %> FTP
        </li>
        <li class="x_form_caption">
          <input id="pptp_algonoff" name="pptp_algonoff" type="checkbox" onChange="checkChange(this)"/><% multilang(LANG_ENABLE); %> PPTP
        </li>      

	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption">
		  <input id="sip_algonoff" name="sip_algonoff" type="checkbox" onChange="checkChange(this)" /><% multilang(LANG_ENABLE); %> SIP
		</li>
		<li class="x_form_input">
		  <input id="h323_algonoff" name="h323_algonoff" type="checkbox" style="margin-top:0px;" onChange="checkChange(this)" /><% multilang(LANG_ENABLE); %> H323
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption">
		  <input id="rtsp_algonoff" name="rtsp_algonoff" type="checkbox" onChange="checkChange(this)"/><% multilang(LANG_ENABLE); %> RTSP
		</li>
		<li class="x_form_input">
		  <input id="l2tp_algonoff" name="l2tp_algonoff" type="checkbox" style="margin-top:0px;" onChange="checkChange(this)"/><% multilang(LANG_ENABLE); %> L2TP
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption">
		  <input id="ipsec_algonoff" name="ipsec_algonoff" type="checkbox" onChange="checkChange(this)"/><% multilang(LANG_ENABLE); %> IPSEC
		</li>
		<li class="x_form_input" style="display:none" >
		  <input id="pptp_algonoff" name="pptp_algonoff" type="checkbox" style="margin-top:0px;" onChange="checkChange(this)"/><% multilang(LANG_ENABLE); %> PPTP
		</li>
	</ul>
	<div class="x_form_save" onmouseover="$H('');" onmouseout="$H();">
		<input type="submit" class="btn_save" name="apply" value="<% multilang(LANG_APPLY_CHANGES); %>" />
		<input type="button" class="btn_cancel" value="<% multilang(LANG_CANCEL); %>" onclick="onCancel();"/>
		<input type="hidden" value="/nat.asp" name="submit-url">
	</div>
</div>
</div>

</form>

<form action=/boaform/formDMZ method=POST name="formDMZ" id="formDMZ">
<script type="text/javascript">WriteMainTitle("DMZ <% multilang(LANG_CONFIGURATION); %>","dmz_status");</script>
<div id ="x_dmz_status" class="x_main_content">

<div class="x_sub_title">NAT-<% multilang(LANG_DMZ_HOST); %></div>
<div class="x_form_area">

	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_WAN_LIST); %>：</li>
		<li class="x_form_input">
			<select name="ifname" id="ifname" style="width:200px "> <% if_wan_list("rt"); %> </select>
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_ENABLE); %> DMZ：</li>
		<li class="x_form_input">
			<input id="dmzcap" name="dmzcap" type="checkbox"  onChange="checkChangedmz(this)" <% checkWrite("dmz_enable"); %>/>
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_LAN_IP_ADDRESS); %>：</li>
		<li class="x_form_input">
			<input id="ip" name="ip" type="text" style="width:120px;" maxlength="15" onkeypress="return OnKeyPress(event, X_INPUT_IP);" value="<% getInfo("dmzHost"); %>"/>
		</li>
	</ul>
	<div class="x_form_save" onmouseover="$H('');" onmouseout="$H();">
		<input type="submit" name="save" class="btn_save" value="<% multilang(LANG_APPLY_CHANGES); %>" onClick="return saveClick()"/>
		<input type="button" class="btn_cancel" value="<% multilang(LANG_CANCEL); %>" onclick="onCancel();"/>
		<input type="hidden" value="/nat.asp" name="submit-url">
	</div>
</div>

</div>
<script type="text/javascript"> 
//	with ( document.forms['formDMZ'] ){
	ifIdx = <% getInfo("dmzWan"); %>;
	if (ifIdx != 65535)
		document.getElementById("ifname").value = ifIdx;
	else
		document.getElementById("ifname").selectedIndex = 0;
	 updateState(); 
//	}
</script>
</form>

<form action="/boaform/admin/formVrtsrv" method="post" id="Vrtsrv" names="Vrtsrv">
<script type="text/javascript">WriteMainTitle("<% multilang(LANG_VIRTUAL_SERVER_SETUP); %>", "virtual_pc");</script>
<div id="x_virtual_pc" class="x_main_content">

<div class="x_sub_title"><% multilang(LANG_VIRTUAL_SERVER_SETUP); %></div>
<div class="x_form_area">

    <ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_SERVER_NAME); %>：</li>
		<li class="x_form_input">
			<input type="text"  id="cusSrvName" name="cusSrvName"></td>
		</li>
	</ul>
	 <ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_SELF_DEFINED_SERVER); %>：</li>
		<li class="x_form_input">
			<input type="radio" name="radiosrv" onclick="on_mode()" value="auto" checked>
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_SERVICE); %>：</li>
		<li class="x_form_input">
			<input type="radio" name="radiosrv" onclick="on_mode()" value="auto" checked>
			<select name="srvName" id="srvName" onChange="on_change(this.selectedIndex);">
				<option value="none"><% multilang(LANG_SELECT); %>...</option>
			</select>
		</li>
	</ul>
    <ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_IP_PROTOCOL); %>：</li>
		<li class="x_form_input">
			<select id="protoType" name="protoType">
				<option value="1">TCP</option>
				<option value="2">UDP</option>
				<option value="4">Both</option>
			</select>
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_WAN_PORT_RANGE); %>：</li>
		<li class="x_form_input">
			<input id="wanStartPort" name="wanStartPort" type="text" value="" style="width: 80px;" maxlength="5" onkeypress="return OnKeyPress(event, X_INPUT_NUM);" />
			<input id="wanEndPort" name="wanEndPort" type="text" value="" style="width: 80px;" maxlength="5" onkeypress="return OnKeyPress(event, X_INPUT_NUM);" />
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_WAN_IP_ADDRESS); %>：</li>
		<li class="x_form_input">
			<input id="remotehost" name="remotehost" type="text" value="" style="width: 120px;" maxlength="15" onkeypress="return OnKeyPress(event, X_INPUT_IP);" />
		</li>
	</ul>

	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_LAN_IP_PORT); %>：</li>
		<li class="x_form_input">
			<input id="lanPort" name="lanPort" type="text" value="" style="width: 80px;" maxlength="5" onkeypress="return OnKeyPress(event, X_INPUT_NUM);" />
		</li>
	</ul>

	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_LAN_IP_ADDRESS); %>：</li>
		<li class="x_form_input">
			<input id="serverIp" name="serverIp" type="text" value="" style="width: 120px;" maxlength="15" onkeypress="return OnKeyPress(event, X_INPUT_IP);" />
		</li>
	</ul>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_PORT_MAPPING_TYPE); %>：</li>
		<li class="x_form_input">
			<select id="mappingType" name="mappingType" style="width: 120px;" maxlength="15">
				<option value="0">N-to-N</option>
				<option value="1">N-to-1</option>
			</select>
		</li>
	</ul>
<div style="text-align: left; display:none;">
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_PORT_MAPPING_ENABLE); %>：</li>
		<li class="x_form_input">
			<input id="rule_enable" type="checkbox" />
		</li>
	</ul>
</div>
	<ul class="x_form_line" onmouseover="$H('');" onmouseout="$H();">
		<li class="x_form_caption"><% multilang(LANG_WAN_LIST); %>：</li>
		<li class="x_form_input">
			<select id="ext_if" name="ext_if" onclick="on_extif()"> <% if_wan_list("rt"); %> </select>
		</li>
	</ul>

<div id="div_Vrtsrv" name="div_Vrtsrv">				
<table id="lstrc" class="x_table">
<tbody>
	<tr>
	<th><% multilang(LANG_SERVER_NAME); %></th>
	<th><% multilang(LANG_EXTERNAL); %> <% multilang(LANG_START_PORT); %></th>
	<th><% multilang(LANG_EXTERNAL); %> <% multilang(LANG_END_PORT); %></th>
	<th><% multilang(LANG_IP_PROTOCOL); %></th>
	<th><% multilang(LANG_INTERNAL); %> <% multilang(LANG_START_PORT); %></th>
	<th><% multilang(LANG_INTERNAL); %> <% multilang(LANG_END_PORT); %></th>
	<th><% multilang(LANG_SERVER_IP_ADDR); %></th>
	<th>WAN <% multilang(LANG_INTERFACE); %></th>
	<th><% multilang(LANG_DELETE); %></th>
	</tr>
</tbody>
</table>
</div>
<div class="x_form_save">
	<input type="button" class="btn_save" onClick="on_submit_add();" value="<% multilang(LANG_ADD); %>">
	<input type="button" class="btn_cancel" onClick="on_submit_delete();" value="<% multilang(LANG_DELETE); %>">
	<input type="hidden" id="action" name="action" value="delete">
	<input type="hidden" name="bcdata" value="le">
	<input type="hidden" name="submit-url" value="/nat.asp">
</div>

</div>
</div>
</form>


<div style="clear:both;"></div>

</div> <!-- end of div[content] -->

</div>

</div>

</body>
</html>




