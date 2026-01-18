<% SendWebHeadStr();%>
<META HTTP-EQUIV=Refresh CONTENT="10; URL=status.asp">
<title><% multilang(LANG_DEVICE_STATUS); %></title>
<script>
var getObj = null;
var ledstatus = 0;
<% initLedStatus(); %>

function ledswitch()
{
	//bit 0-1: internet led off 0 ; led green 1; led red 2
	//bit 2: PON led off 0; on 1
	//bit 4: eth1 on: 1; off: 0
	//bit 5: eth2 on: 1; off: 0
	//bit 6: eth3 on: 1; off: 0
	//bit 7: eth4 on: 1; off: 0
	//bit 8: wifi  on : 1; off: 0
	//bit 9: phone1 on:1 ; off:0
	//bit 10: phone1 on:1; off:0

	if((ledstatus & 0x3) == 0)
	{
		//alert("internet off");
		document.getElementById("InternetLed").className = "istatus off";
		document.getElementById('red_a').style.display = 'block';
	}
	else if((ledstatus & 0x3) == 1)
	{
		//alert("internet on");
		document.getElementById("InternetLed").className = "istatus on";
		document.getElementById('red_a').style.display = 'none';

	}
	else if((ledstatus & 0x3) == 2)
	{
		//alert("internet red");
		document.getElementById("InternetLed").className = "istatus red";
		document.getElementById('red_a').style.display = 'none';
	}

	if((ledstatus & 0x4) == 0)
	{
		//alert("pon off");
		document.getElementById("PonLed").className = "istatus off";
		document.getElementById('red_b').style.display = 'block';
	}
	else if((ledstatus & 0x4) == 4)
	{
		//alert("pon on");
		document.getElementById("PonLed").className = "istatus on";
		document.getElementById('red_b').style.display = 'none';
	}
}

function modifyClick(url)
{
	var wide=600;
	var high=400;
	if (document.all)
		var xMax = screen.width, yMax = screen.height;
	else if (document.layers)
		var xMax = window.outerWidth, yMax = window.outerHeight;
	else
	   var xMax = 640, yMax=480;
	var xOffset = (xMax - wide)/2;
	var yOffset = (yMax - high)/3;
	var settings = 'width='+wide+',height='+high+',screenX='+xOffset+',screenY='+yOffset+',top='+yOffset+',left='+xOffset+', resizable=yes, toolbar=no,location=no,directories=no,status=no,menubar=no,scrollbars=yes';
	window.open( url, 'Status_Modify', settings );
}

function disButton(id)
{
	getObj = document.getElementById(id);
	window.setTimeout("getObj.disabled=true", 100);
	return false;
}

function on_init()
{
	ledswitch();
	
	// Mason Yu for IPv6
	if (!<% checkWrite("IPv6Show"); %>) {
		if (document.getElementById)  // DOM3 = IE5, NS6
		{
			document.getElementById('ipv6DefaultGW').style.display = 'none';
		}
		else {
			if (document.layers == false) // IE4
			{
				document.all.ipv6DefaultGW.style.display = 'none';
			}
		}
	}
	
	if(<% checkWrite("defaultfactory"); %>)
	{
		alert("<% multilang(LANG_IT_IS_RECOMMENDED_TO_IMPROVE_THE_ACCESS_PASSWORD_OF_TWO_WIRELESS_NETWORKS_TO_IMPROVE_THE_SECURITY); %>");
	}
	return true;
}

function on_submit(obj)
{
	obj.isclick = 1;
	postTableEncrypt(document.status.postSecurityFlag, document.status);
	return true;
}

</script>
</head>

<body onLoad="on_init();">
<div class="intro_main ">
	<p class="intro_title"><% multilang(LANG_DEVICE_STATUS); %></p>
	<p class="intro_content"><% multilang(LANG_PAGE_DESC_DEVICE_STATUS_SETTING); %></p>
</div>

<div id="statusbox">
	<table>
		<tr>
			<td width="480"></a></td>
			<td width="95">LED: </td>
			<td width="75">Internet</td>
			<td width="55">PON</td>
		</tr>
		<tr>
			<td width="480"></a></td>
			<td width="95"></td>
			<td width="75"><span id="InternetLed" class="istatus  off ">&nbsp;&nbsp;&nbsp;</span></td>
			<td width="55"><span id="PonLed" class="istatus  off ">&nbsp;&nbsp;&nbsp;</span></td>
		</tr>
		<tr nowrap="nowrap">
			<td width="480"></a></td>
			<td width="95"></td>
			<td width="75">
				<div id="red_a" style="display: none;">
				<% checkWrite("internet_down_cause"); %>
				</div>
			</td>
			<td width="55">
				<div id="red_b" style="display: none;">
				<% checkWrite("pon_down_cause"); %>
				</div>
			</td>
		</tr>
	</table>
</div>

<form action=/boaform/admin/formStatus method=POST name="status2">
<div class="column">
	<div class="column_title">
		<div class="column_title_left"></div>
			<p><% multilang(LANG_SYSTEM); %></p>
		<div class="column_title_right"></div>
	</div>

	<div class="data_common">
		<table>
			<tr>
				<th width=40%><% multilang(LANG_DEVICE_NAME); %></th>
				<td width=60%><% getInfo("name"); %></td>
			</tr>
			<tr>
				<th width=40%><% multilang(LANG_UPTIME); %></th>
				<td width=60%><% getInfo("uptime"); %></td>
			</tr>
			<!--
			<tr bgcolor="#EEEEEE">
			<td width=40%><font size=2><b><% multilang(LANG_DATE); %>/<% multilang(LANG_TIME); %></b></td>
			<td width=60%><font size=2><% getInfo("date"); %></td>
			</tr>
			-->
			<tr>
				<th width=40%><% multilang(LANG_FIRMWARE_VERSION); %></th>
				<td width=60%><% getInfo("fwVersion"); %></td>
			</tr>
			<tr>
				<th width=40%><% multilang(LANG_DATE_OF_PUBLICATION); %></th>
				<td width=60%><% getInfo("buildTime"); %></td>
			</tr>
			<tr>
				<th width=40%><% multilang(LANG_SERIAL_NUMBER); %></th>
				<td width=60%><% getInfo("rtk_serialno"); %></td>
			</tr>
			<tr>
				<th width=40%><% multilang(LANG_HARDWARE_VERSION); %></th>
				<td width=60%><% getInfo("cwmp_hw_ver"); %></td>
			</tr>
			<tr>
				<th width=40%><% multilang(LANG_SOFTWARE_VERSION); %></th>
				<td width=60%><% getInfo("fwVersion"); %></td>
			</tr>
			<tr>
				<th width=40%><% multilang(LANG_MANUFACTURER); %></th>
				<td width=60%><% getInfo("cwmp_manufaturer"); %></td>
			</tr>
			<tr>
				<th width=40%><% multilang(LANG_PRODUCT_CLASS); %></th>
				<td width=60%><% getInfo("cwmp_productclass"); %></td>
			</tr>
			<% DSLVer(); %>
			<% cpuUtility(); %>
			<% memUtility(); %>
			<tr <% checkWrite("bridge-only"); %>>
				<th width=40%><% multilang(LANG_NAME_SERVERS); %></th>
				<td width=60%><% getNameServer(); %></td>
			</tr>
			<tr <% checkWrite("bridge-only"); %>>
				<th width=40%>IPv4 <% multilang(LANG_DEFAULT_GATEWAY); %></th>
				<td width=60%><% getDefaultGW(); %></td>
			</tr>
			<tr id='ipv6DefaultGW' <% checkWrite("bridge-only"); %>>
				<th width=40%>IPv6 <% multilang(LANG_DEFAULT_GATEWAY); %></th>
				<td width=60%><% getDefaultGW_ipv6(); %></td>
			</tr>
		</table>
	</div>	
</div>

<table>
<!--
<tr>
<td width=100% colspan="2" bgcolor="#008000"><font color="#FFFFFF" size=2><b><% multilang(LANG_ADSL); %></b></font></td>
</tr>
<tr bgcolor="#EEEEEE">
<td width=40%><font size=2><b><% multilang(LANG_OPERATIONAL_STATUS); %></b></td>
<td width=60%><font size=2><% getInfo("dslstate"); %></td>
</tr>
<tr bgcolor="#DDDDDD">
<td width=40%><font size=2><b><% multilang(LANG_UPSTREAM_SPEED); %></b></td>
<td width=60%><font size=2><% getInfo("adsl-drv-rate-us"); %>&nbsp;kbps
&nbsp;</td>
</tr>
<tr bgcolor="#EEEEEE">
<td width=40%><font size=2><b><% multilang(LANG_DOWNSTREAM_SPEED); %></b></td>
<td width=60%><font size=2><% getInfo("adsl-drv-rate-ds"); %>&nbsp;kbps
&nbsp;</td>
</tr>
-->
</table>
<% DSLStatus(); %>
<div class="column">
	<div class="column_title">
		<div class="column_title_left"></div>
		<p><% multilang(LANG_LAN_CONFIGURATION); %></p>
		<div class="column_title_right"></div>
	</div>
	<div class="data_common">
	<table>
		<tr>
			<th width=40%><% multilang(LANG_IP_ADDRESS); %></th>
			<td width=60%><% getInfo("lan-ip"); %></td>
		</tr>
		<tr>
			<th width=40%><% multilang(LANG_SUBNET_MASK); %></th>
			<td width=60%><% getInfo("lan-subnet"); %></td>
		</tr>
		<% DHCPSrvStatus(); %>
		<tr>
			<th width=40%><% multilang(LANG_MAC_ADDRESS); %></th>
			<td width="60%" style="text-transform: uppercase"><% getInfo("elan-Mac"); %></td>
		</tr>
	</table>
	</div>
</div>
</form>

<form action=/boaform/admin/formStatus method=POST name="status">
<div class="column" <% checkWrite("bridge-only"); %>>
	<div class="column_title">
		<div class="column_title_left"></div>
		<p><% multilang(LANG_WAN_CONFIGURATION); %></p>
		<div class="column_title_right"></div>
	</div>
	<div class="data_common data_vertical">
		<table>
			<% wanConfList(); %>
		</table>
	</div>
</div>
<% wan3GTable(); %>
<% wanPPTPTable(); %>
<% wanL2TPTable(); %>
<% wanIPIPTable(); %>
<div class="btn_ctl">
	<input type="hidden" value="/admin/status.asp" name="submit-url">
	<input class="link_bg" type="submit" value="<% multilang(LANG_REFRESH); %>" name="refresh" onClick="return on_submit(this)">&nbsp;&nbsp;
	<!--
	<input type="button" value="Modify" name="modify" onClick="modifyClick('/admin/date.asp')">
	-->
	<input type="hidden" name="postSecurityFlag" value="">
</div>	
</form>
</body>
</html>
