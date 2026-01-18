<% cmccEnterpriseHtmlCommonHead(); %>

<link href="style/default.css" type="text/css" rel="stylesheet" />
<script type="text/javascript">

<% initProductInfo(); %>
var OntStatus = {};
var WanStatus = {
	WanList : []
};

var status_list	= ["<% multilang(LANG_LINK_DOWN); %>", "<% multilang(LANG_LINK_UP); %>", "<% multilang(LANG_CONNECTING); %>", "<% multilang(LANG_CONNECT_MODE); %>"];
var almInfo	= ["NONE", "LOS", "LOF", "SF", "SD"];

<% listWanStatus(); %>


var ethers = new Array();
<% listWanStatistics(); %>

Ont.service_state   = 0;
Ont.pon_state       = 0;
Ont.loid_state      = 0;
Ont.itms_register_timeout = 60;


</script>

<script type="text/javascript">
//<![CDATA[

function getElementById(sId)
{
	if (document.getElementById)
	{
		return document.getElementById(sId);
	}
	else if (document.all)
	{
		// old IE
		return document.all(sId);
	}
	else if (document.layers)
	{
		// Netscape 4
		return document.layers[sId];
	}
	else
	{
		return null;
	}
}

function getElementByName(sId)
{    // standard
	if (document.getElementsByName)
	{
		var element = document.getElementsByName(sId);

		if (element.length == 0)
		{
			return null;
		}
		else if (element.length == 1)
		{
			return  element[0];
		}
		return element;
	}
}


function getElement(sId)
{
	 var ele = getElementByName(sId);
	 if (ele == null)
	 {
			return getElementById(sId);
	 }
	 return ele;
}


function getElById(sId)
{
	return getElement(sId);
}

function setDisplay (sId, sh)
{
	var status;
	if (sh > 0)
	{
		status = "";
	}
	else
	{
		status = "none";
	}

	getElement(sId).style.display = status;
}


Ont.CurMainMenu = "status";
Ont.CurSubMenu  = "wanstatus";

function IPv4StatusTable()
{
	var table = "";
	table += "<table id=\"IPv4StatusTable\" class=\"x_table\">";
	table += "<tr>";
	table += "<th style=\"width: 15%;\"><% multilang(LANG_CONNECT_NAME); %></th>";
	table += "<th style=\"width: 5%;\"><% multilang(LANG_INTERFACE); %></th>";
	table += "<th style=\"width: 5%;\"><% multilang(LANG_TYPE); %></th>";
	table += "<th style=\"width: 5%;\">VlanMuxId</th>";
	table += "<th style=\"width: 5%;\">Vlan8021p</th>";
	table += "<th style=\"width: 8%;\">NAT</th>";
	table += "<th style=\"width: 5%;\"><% multilang(LANG_LOOP_DETECTION_STATUS); %></th>";
	table += "<th style=\"width: 10%;\"><% multilang(LANG_IPV4_ADDRESS); %></th>";
	table += "</tr>";
	table += "</table>";

	$("#WanListTableContainer").html(table);

	$.each(WanStatus.WanList, function(wi, wv) {
		if (wv.ip_ver == 2) {
			return true;
		}

		var row = $("#IPv4StatusTable").get(0).insertRow($("#IPv4StatusTable").get(0).rows.length);
		var cname = row.insertCell(0);
		
		var intfname = row.insertCell(1);
		var cmode = row.insertCell(2);
		var muxId = row.insertCell(3);
		var vlanPrio = row.insertCell(4);
		var natEnable = row.insertCell(5);
		var clink = row.insertCell(6);
		//var cvlan = row.insertCell(7);
		var caddr = row.insertCell(7);


		cname.innerHTML = wv.name;
		intfname.innerHTML = wv.intf_name;
		//cenable.innerHTML = (0 != wv.enable)?"启用":"关闭";
		//cvlan.innerHTML = wv.vlan_vid;
		if(-1 == wv.vlan_pbit)
			vlanPrio.innerHTML = "<% multilang(LANG_ELINK_DISABLE); %>";
		else
			vlanPrio.innerHTML = wv.vlan_pbit;
		if(1 == wv.vlan_enable)
			muxId.innerHTML = wv.vlan_vid;
		else
			muxId.innerHTML = "<% multilang(LANG_ELINK_DISABLE); %>";
		natEnable.innerHTML =  (0 != wv.nat)?"<% multilang(LANG_ELINK_ENABLE); %>":"<% multilang(LANG_DISABLED); %>";

		if (0 == wv.cmode) {
			cmode.innerHTML = "<% multilang(LANG_BRIDGE); %>";
		} else {
			if("up" == wv.ip_state)                                                                                                    
				clink.innerHTML = "Connected";
			else if("connecting" == wv.ip_state)
				clink.innerHTML = "Connecting";
			else
				clink.innerHTML = wv.ip_state;
			if(1 == wv.cmode)
			{
				if(0 == wv.ip_mode)
					cmode.innerHTML = "<% multilang(LANG_STATIC_IP); %>";
				else
					cmode.innerHTML = "DHCP";
			}
			else if(2 == wv.cmode)
				cmode.innerHTML = "PPPoE";

			//caddr.innerHTML = wv.ipv4_ip + "/" + wv.ipv4_mask;
			caddr.innerHTML = wv.ipv4_ip;
		}

	});

	RecalcDynamicTableHeight("IPv4StatusTable");
}

function IPv4GWTable()
{
	var table = "";
	table += '<table id="IPv4GWTable" class="x_table">\n';
	table += '<tr>\n';
	table += '<th style="width: 15%;">WAN<% multilang(LANG_NAME); %></th>\n';
	table += '<th style="width: 15%;"><% multilang(LANG_BINDING_PORT); %></th>\n';
	table += '<th style="width: 15%;"><% multilang(LANG_GATEWAY); %></th>\n';
	table += '<th style="width: 15%;"><% multilang(LANG_PRIMARY_DNS); %></th>\n';
	table += '<th style="width: 15%;"><% multilang(LANG_SECONDARY_DNS); %></th>\n';
	table += '</tr>\n';
	table += '</table>\n';

	$("#WanListTableContainerGW").html(table);

	$.each(WanStatus.WanList, function(wi, wv) {
		if (wv.ip_ver == 2) {
			return true;
		}

		var row = $("#IPv4GWTable").get(0).insertRow($("#IPv4GWTable").get(0).rows.length);
		var cname = row.insertCell(0);
		var bindPort = row.insertCell(1);
		var cgw   = row.insertCell(2);
		var dns1  = row.insertCell(3);
		var dns2  = row.insertCell(4);

		cname.innerHTML = wv.name;

		if (wv.itfGroup != 0) {
			var bindinfo = "";
			
			if (wv.itfGroup & (0x1 << 0))
				bindinfo += "LAN1,";
			if (wv.itfGroup & (0x1 << 1))
				bindinfo += "LAN2,";
			if (wv.itfGroup & (0x1 << 2))
				bindinfo += "LAN3,";
			if (wv.itfGroup & (0x1 << 3))
				bindinfo += "LAN4,";
			if (wv.itfGroup & (0x1 << 4))
				bindinfo += "LAN5,";
			if (wv.itfGroup & (0x1 << 5))
				bindinfo += "LAN6,";
			if (wv.itfGroup & (0x1 << 6))
				bindinfo += "LAN7,";
			if (wv.itfGroup & (0x1 << 7))
				bindinfo += "LAN8,";
			if (wv.itfGroup & (0x1 << 8))
				bindinfo += "SSID1,";
			if (wv.itfGroup & (0x1 << 9))
				bindinfo += "SSID2,";
			if (wv.itfGroup & (0x1 << 10))
				bindinfo += "SSID3,";
			if (wv.itfGroup & (0x1 << 11))
				bindinfo += "SSID4";
			if (wv.itfGroup & (0x1 << 13))
				bindinfo += "SSID5,";
			if (wv.itfGroup & (0x1 << 14))
				bindinfo += "SSID6,";
			if (wv.itfGroup & (0x1 << 15))
				bindinfo += "SSID7,";
			if (wv.itfGroup & (0x1 << 16))
				bindinfo += "SSID8,";

			bindPort.innerHTML = bindinfo.substring(0,bindinfo.length-1);
		}	
		else
			bindPort.innerHTML = "N/A";

		if (0 == wv.bridge) {
			cgw.innerHTML = wv.ipv4_gw;
			//cdns.innerHTML = wv.ipv4_dns1 + "/" + wv.ipv4_dns2;
			dns1.innerHTML = wv.ipv4_dns1;
			dns2.innerHTML = wv.ipv4_dns2;
		}
	});

	RecalcDynamicTableHeight("wanStatusTableGW");
}

function IPv6StatusTable()
{
	var table = "";
	table += '<div class="break_table">\n';
	table += '<table id="IPv6StatusTable" class="x_table">\n';
	table += '<tr>\n';
	table += '<th style=\"width: 12%;\"><% multilang(LANG_CONNECT_NAME); %></th>\n';
	table += '<th style=\"width: 8%;\"><% multilang(LANG_INTERFACE); %></th>\n';
	table += '<th style=\"width: 10%;\"><% multilang(LANG_TYPE); %></th>\n';
	table += '<th style=\"width: 7%;\">VlanMuxId</th>\n';
	table += '<th style=\"width: 5%;\">Vlan8021p</th>\n';
	table += '<th style=\"width: 5%;\">IPv6</th>\n';	
	table += '<th style=\"width: 5%;\">MLD</th>\n';
	table += '<th style=\"width: 10%;\"><% multilang(LANG_LOOP_DETECTION_STATUS); %></th>\n';
	table += '<th style=\"width: 25%;\"><% multilang(LANG_IPV6_ADDRESS2); %></th>\n';
	table += '<th style=\"width: 13%;\"><% multilang(LANG_MAPE_BMR_LOCAL_IPV6_PREFIX); %></th>\n';
	table += '</tr>\n';
	table += '</table>';
	table += '</div>';
	
	$("#WanListTableContainerIpv6").html(table);

	$.each(WanStatus.WanList, function(wi, wv) {
		if (wv.ip_ver < 2) {
			return true;
		}

		var row = $("#IPv6StatusTable").get(0).insertRow($("#IPv6StatusTable").get(0).rows.length);
		
		var cname = row.insertCell(0);
		var intName = row.insertCell(1);
		var cmode = row.insertCell(2);
		var muxVid = row.insertCell(3);
		var vPri = row.insertCell(4);
		var cenable = row.insertCell(5);
		var mld = row.insertCell(6);
		var stat = row.insertCell(7);
		var caddr = row.insertCell(8);
		var cprefix = row.insertCell(9);

		cname.innerHTML = wv.name;
		intName.innerHTML = wv.intf_name;
		if (0 == wv.cmode) {
			cmode.innerHTML = "桥接";
		} else {
			if(1 == wv.cmode)
			{
				if(0 == wv.ipv6_dhcp)
				{
					if(1 == wv.ipv6_addrmode)
						cmode.innerHTML = "SLAAC";
					else if(2 == wv.ipv6_addrmode)
						cmode.innerHTML = "<% multilang(LANG_MAPE_BMR_LOCAL_IPV6_PREFIX); %>";
					else if(16 == wv.ipv6_addrmode)
						cmode.innerHTML = "DHCP";
				}else
					cmode.innerHTML = "DHCP";
			}
			else if(2 == wv.cmode)
				cmode.innerHTML = "PPPoE";
		}
		if(1 == wv.vlan_enable)
			muxVid.innerHTML = wv.vlan_vid;
		else
			muxVid.innerHTML = "<% multilang(LANG_ELINK_DISABLE); %>";
		vPri.innerHTML = wv.vlan_pbit;
		cenable.innerHTML = (0 != wv.enable)?"<% multilang(LANG_ELINK_ENABLE); %>":"<% multilang(LANG_DISABLED); %>";
		mld.innerHTML = (0 != wv.mld)?"<% multilang(LANG_ELINK_ENABLE); %>":"<% multilang(LANG_DISABLED); %>";
		if("up" == wv.ip_state)                                                                                                    
			stat.innerHTML = "Connected";
		else if("connecting" == wv.ip_state)
			stat.innerHTML = "Connecting";
		else
			stat.innerHTML = wv.ip_state;
		caddr.innerHTML = wv.ipv6_addr;
		cprefix.innerHTML = wv.ipv6_prefix;
	});

	RecalcDynamicTableHeight("IPv6StatusTable");
}


function IPv6GWTable()
{
	var table = "";
	table += '<table id="IPv6GWTable" class="x_table">';
	table += '<tr>';
	table += '<th style="width: 15%;"><% multilang(LANG_CONNECT_NAME); %></th>';
	table += '<th style="width: 15%;"><% multilang(LANG_BINDING_PORT); %></th>';
	table += '<th style="width: 15%;"><% multilang(LANG_IPV6_GATEWAY); %></th>';
	table += '<th style="width: 15%;">IPv6<% multilang(LANG_PRIMARY_DNS); %></th>';
	table += '<th style="width: 15%;">IPv6<% multilang(LANG_SECONDARY_DNS); %></th>';
	table += '<th style="width: 15%;"><% multilang(LANG_AFTR_DOMAIN); %></th>';
	table += '</tr>';
	table += '</table>';

	$("#WanListTableContainerIpv6GW").html(table);

	$.each(WanStatus.WanList, function(wi, wv) {
		if (wv.ip_ver < 2) {
		return true;
		}

		var row = $("#IPv6GWTable").get(0).insertRow($("#IPv6GWTable").get(0).rows.length);
		var cname = row.insertCell(0);
		var bindPort = row.insertCell(1);
		var v6gw = row.insertCell(2);
		var dns1 = row.insertCell(3);
		var dns2 = row.insertCell(4);
		var aftr = row.insertCell(5);
		
		cname.innerHTML = wv.name;
		
		if (wv.itfGroup != 0) {
			var bindinfo = "";
			if (wv.itfGroup & (0x1 << 0))
				bindinfo += "LAN1,";
			if (wv.itfGroup & (0x1 << 1))
				bindinfo += "LAN2,";
			if (wv.itfGroup & (0x1 << 2))
				bindinfo += "LAN3,";
			if (wv.itfGroup & (0x1 << 3))
				bindinfo += "LAN4,";
			if (wv.itfGroup & (0x1 << 4))
				bindinfo += "LAN5,";
			if (wv.itfGroup & (0x1 << 5))
				bindinfo += "LAN6,";
			if (wv.itfGroup & (0x1 << 6))
				bindinfo += "LAN7,";
			if (wv.itfGroup & (0x1 << 7))
				bindinfo += "LAN8,";
			if (wv.itfGroup & (0x1 << 8))
				bindinfo += "SSID1,";
			if (wv.itfGroup & (0x1 << 9))
				bindinfo += "SSID2,";
			if (wv.itfGroup & (0x1 << 10))
				bindinfo += "SSID3,";
			if (wv.itfGroup & (0x1 << 11))
				bindinfo += "SSID4";
			if (wv.itfGroup & (0x1 << 13))
				bindinfo += "SSID5,";
			if (wv.itfGroup & (0x1 << 14))
				bindinfo += "SSID6,";
			if (wv.itfGroup & (0x1 << 15))
				bindinfo += "SSID7,";
			if (wv.itfGroup & (0x1 << 16))
				bindinfo += "SSID8,";
			bindPort.innerHTML = bindinfo.substring(0,bindinfo.length-1);
		}
		else
			bindPort.innerHTML = "N/A";
			
		if (0 == wv.bridge) {
			v6gw.innerHTML = wv.ipv6_gw;
			dns1.innerHTML = wv.ipv6_dns1;
			dns2.innerHTML = wv.ipv6_dns2;
			aftr.innerHTML = wv.dslite_AFTR;
		}
	});

	RecalcDynamicTableHeight("wanStatusTableIpv6GW");
}

function WebInit()
{
	$("#div_save").hide();
	$("#div_pon").hide();
	if(Ont.dev_uplink_type == "Lan")
		$("#gpon_status").hide();

	if (1 == Ont.ProtocolVer)
	{
		$("#ipv6_status").hide();
	}

	IPv4StatusTable();
	IPv4GWTable();

	if (Ont.ProtocolVer > 1)
	{
		IPv6StatusTable();
		IPv6GWTable();
	}


	//$("#tx_power").html(OntStatus.txPower.toString());
	//$("#rx_power").html(OntStatus.rxPower.toString());

	FreshWaninfo();
	RecalcHelpHeight();	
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

function FreshWaninfo()
{

	if (wanDetail.rows) {
		while (wanDetail.rows.length > 2)
			wanDetail.deleteRow(2);
	}

	for (var i = 0; i < ethers.length; i++) {
		var row = wanDetail.insertRow(i + 2);

		row.nowrap = true;
		row.style.verticalAlign = "top";
		row.style.textAlign = "center";

		var cell = row.insertCell(0);
		cell.className = "x_td1";
		cell.innerHTML = ethers[i].ifname;
		cell = row.insertCell(1);
		cell.className = "x_td2";
		cell.innerHTML = ethers[i].rx_bytes;
		cell = row.insertCell(2);
		cell.className = "x_td2";
		cell.innerHTML = ethers[i].rx_packets;
		cell = row.insertCell(3);
		cell.className = "x_td2";
		cell.innerHTML = ethers[i].rx_errors;
		cell = row.insertCell(4);
		cell.className = "x_td2";
		cell.innerHTML = ethers[i].rx_dropped;
		cell = row.insertCell(5);
		cell.className = "x_td2";
		cell.innerHTML = ethers[i].tx_bytes;
		cell = row.insertCell(6);
		cell.className = "x_td2";
		cell.innerHTML = ethers[i].tx_packets;
		cell = row.insertCell(7);
		cell.className = "x_td2";
		cell.innerHTML = ethers[i].tx_errors;
		cell = row.insertCell(8);
		cell.className = "x_td2";
		cell.innerHTML = ethers[i].tx_dropped;
	}
}

</script>
</head>
<body id="x_root_body">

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

<form id="XForm" name="XForm" method="post" action="">
<input id="XWebPageName" name="XWebPageName" type="hidden" value="" />



<script type="text/javascript">WriteMainTitle("IPv4<% multilang(LANG_CONNECT_STATUS); %>", "ipv4_status");</script>
<div id="x_ipv4_status" class="x_main_content">

<div class="x_sub_title">IPv4<% multilang(LANG_CONNECT_STATUS); %></div>
<div class="x_form_area">
<script type="text/javascript">WriteDynamicTable("", "WanListTableContainer");</script>
<script type="text/javascript">WriteDynamicTable("", "WanListTableContainerGW");</script>
</div>

</div>

<script type="text/javascript">WriteMainTitle("IPv6<% multilang(LANG_CONNECT_STATUS); %>", "ipv6_status");</script>
<div id="x_ipv6_status" class="x_main_content">

<div class="x_sub_title">IPv6<% multilang(LANG_CONNECT_STATUS); %></div>
<div class="x_form_area">
<script type="text/javascript">WriteDynamicTable("", "WanListTableContainerIpv6");</script>
<script type="text/javascript">WriteDynamicTable("", "WanListTableContainerIpv6GW");</script>
</div>

</div>

<script type="text/javascript">WriteMainTitle(wanPhyType?"PON<% multilang(LANG_INTERFACE_STATUS); %>":"<% multilang(LANG_ETHERNET_UPLINK); %><% multilang(LANG_INTERFACE_STATUS); %>", "gpon_status");</script>
<div id="x_gpon_status" class="x_main_content">

<div class="x_sub_title"><% multilang(LANG_UPLINK_STATUS); %></div>
<div class="x_form_area">
<div id="ethPortInfo" style="display: none;">
<table  class="x_table">
	<tbody>
	<script>
		document.write('<tr><td class="x_td1" width="25%"><% multilang(LANG_UPLINK_CONN_STATUS); %></td><td class="x_td3">'+(wanLinkStatus?'Up':'Down')+'</td></tr>');
		document.write('<tr><td class="x_td1"><% multilang(LANG_CONNECT_RATE); %></td><td class="x_td3">'+'Auto'+'</td></tr>');
		document.write('<tr><td class="x_td1"><% multilang(LANG_LINK_MODE); %></td><td class="x_td3">'+'Auto'+'</td></tr>');
	</script>
	</tbody>
</table>
<br>
<div class="x_sub_title"><% multilang(LANG_LINK_PERFORMANCE_STATISTICS); %></div>
<div class="x_form_area">
<table id="wanDetail" class="x_table" border="1" cellpadding="1" cellspacing="1" width="100%">
   <tr class="tr" align="center" nowrap>
		<td rowspan="2" class="x_td1"><% multilang(LANG_INTERFACES); %></td>
		<td colspan="4" class="x_td1"><% multilang(LANG_RX); %></td>
		<td colspan="4" class="x_td1"><% multilang(LANG_TX); %></td>
	</tr>
   <tr class="tr" align="center" nowrap>
		<td class="x_td1">Bytes</td>
		<td class="x_td1">Pkts</td>
		<td class="x_td1">Errs</td>
		<td class="x_td1">Drops</td>
		<td class="x_td1">Bytes</td>
		<td class="x_td1">Pkts</td>
		<td class="x_td1">Errs</td>
		<td class="x_td1">Drops</td>
	</tr>
</table>
</div>
</div>
<div id="PonDetail" style="display: none;">
	<table class="x_table" border="1">
	    <tr>
	    	<td class='dhb' colspan='2' align="center"><% multilang(LANG_LINK_PERFORMANCE_STATISTICS); %></td>
	    </tr>
		<tr>
			<td class="hdb" width="20%" >PON<% multilang(LANG_LINK_PERFORMANCE_STATUS); %></td>
			<td width="360" class="hdt" id="PON_state"><% showgpon_status(); %></td>
		</tr>
		<tr>
			<td class="hdb">FEC<% multilang(LANG_MAC_MAP_ENABLE); %></td>
			<td class="hdt" id="FEC">
			<script language=JavaScript type=text/javascript>
			if(document.getElementById("PON_state").innerText == "<% multilang(LANG_LINK_DOWN1); %>")
					document.getElementById("FEC").innerHTML="-";
				else
				    document.getElementById("FEC").innerHTML="enable";
			</script> 
			</td>
		</tr>
		<tr>
			<td class="hdb"><% multilang(LANG_ENCRPYT_MODE); %></td>
			<td class="hdt" id="encryption">
			<script language=JavaScript type=text/javascript>
			if(document.getElementById("PON_state").innerText == "<% multilang(LANG_LINK_DOWN1); %>")
					document.getElementById("encryption").innerHTML="-";
				else
				    document.getElementById("encryption").innerHTML="<% ponGetStatus("gpon-encryption"); %>";
			</script> 					
			</td>
		</tr>
		<tr>
			<td class="hdb"><% multilang(LANG_ALARM_INFO); %></td>
			<td class="hdt" id ="alarm">
			<script language=JavaScript type=text/javascript>
				if(document.getElementById("PON_state").innerText == "<% multilang(LANG_LINK_DOWN1); %>")
					document.getElementById("alarm").innerHTML="<% multilang(LANG_LINK_DOWN2); %>";
				else
				    document.getElementById("alarm").innerHTML="<% multilang(LANG_NO_ALARM); %>";

			</script> 
			</td> 
		</tr>

	</table>
	<br>

	<table class="x_table" border="1" >
		<tr>
			<td class='hdb' colspan='2' align="center"><% multilang(LANG_LINK_PERFORMANCE_STATISTICS); %></TD>
		</tr>
		<tr>
			<td class="hdb"><% multilang(LANG_PON_TX_PKTS); %></td>
			<td class="hdt" width="360"><% ponGetStatus("packets-sent"); %></td>
		</tr>
		<tr>
			<td class="hdb"><% multilang(LANG_PON_RX_PKTS); %></td>
			<td class="hdt"><% ponGetStatus("packets-received"); %></td>
		</tr>
	</table>
	<br>

	<table class="x_table" border="1" cellpadding="1" cellspacing="1" >
		<tr>
			<td class='hdb' colspan='2' align="center"><% multilang(LANG_PON_MODEL_INFO); %></TD>
		</tr>
		<tr>
			<td class="hdb" width="20%"><% multilang(LANG_PON_TX_POWER); %></td>
			<td class="hdt" width="360"><% ponGetStatus("tx-power"); %></td>
		</tr>
		<tr>
			<td class="hdb"><% multilang(LANG_PON_RX_POWER); %></td>
			<td class="hdt"><% ponGetStatus("rx-power"); %></td>
		</tr>
		<tr>
			<td class="hdb"><% multilang(LANG_VOLTAGE); %></td>
			<td class="hdt"><% ponGetStatus("voltage"); %> </td>
		</tr>
		<tr>
			<td class="hdb"><% multilang(LANG_PON_WORK_CURRENT); %></td>
			<td class="hdt"><% ponGetStatus("bias-current"); %></td>
		</tr>
		<tr>
			<td class="hdb"><% multilang(LANG_PON_WORK_TEMP); %></td>
			<td class="hdt"><% ponGetStatus("temperature"); %></td>
		</tr>
	</table>
</div>
<script type="text/javascript">
	if(wanPhyType == 1)
	{
		setDisplay('ethPortInfo', 1);
		setDisplay('PonDetail', 1);
	}
	else
	{
		setDisplay('ethPortInfo', 1);
		setDisplay('PonDetail', 0);		
	}
</script>
</div>
</div>


<div id="div_save" class="x_form_save">
	<input type="button" id="btn_save" class="btn_save" value="<% multilang(LANG_CONFIRM); %>" />
	<input type="button" id="btn_cancel" class="btn_cancel" value="<% multilang(LANG_CANCEL); %>" />
</div>

</form>
<div style="clear:both;"></div>

</div> <!-- end of div[content] -->

</div>

</div>





</body></html>
