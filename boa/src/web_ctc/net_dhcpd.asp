<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<!--系统默认模板-->
<HTML>
<HEAD>
<TITLE>中国电信-DHCP</TITLE>
<META http-equiv=pragma content=no-cache>
<META http-equiv=cache-control content="no-cache, must-revalidate">
<META http-equiv=content-type content="text/html; charset=utf-8">
<META http-equiv=content-script-type content=text/javascript>
<!--系统公共css-->
<STYLE type=text/css>
@import url(/style/default.css);
</STYLE>
<!--系统公共脚本-->
<SCRIPT language="javascript" src="common.js"></SCRIPT>
<SCRIPT language="javascript" type="text/javascript">

var popUpWin=0;

var cgi = new Object();
<%init_dhcpmain_page();%>

var old_lan_ip = null;

/*autoDhcp_enable*/
var autoDhcp_enable = <%checkWrite("autoDhcpEnable"); %>;
var dnsTrap_enable = <%checkWrite("dnsTrapEnable"); %>;
var dnsRealy_enable = <%checkWrite("dnsRealyenable"); %>;

/****auto dhcp***/
function show_autodhcp()
{
	if(autoDhcp_enable){
		document.write("<tr>");
		document.write("<td colspan=\"2\"><input type=\"radio\" name=\"uDhcpType\" value = \"4\" onClick=\"typeClick(this)\">&nbsp;&nbsp;启用DHCP AUTO(在Bridge和Repeater模式时有效)</td>");
		document.write("</tr>");				
	}
}

function show_dnstrap()
{
	if(dnsTrap_enable){
		document.write("<div id=\"dnstrap\">");
		document.write("<table border=\"0\" cellpadding=\"0\" cellspacing=\"0\">");
		document.write("<tr>");
		document.write("<td width=\"60\">AP域名:</td>");
		document.write("<td><input type=\"text\" name=\"dnstrap\" value=<% getInfo(\"domain-name\"); %>></td>");
		document.write("</tr>");
		document.write("</table>");
		document.write("</div>");
		document.write("<br>");
		
	}
}


/********************************************************************
**          on document load
********************************************************************/

function on_init()
{
	sji_docinit(document, cgi);
	typeClick();
	old_lan_ip = document.forms[0].uIp.value;
}

/********************************************************************
**          on document update
********************************************************************/
function typeClick(obj)
{
	with ( document.forms[0])
	{
		if(uDhcpType[0].checked  == true)
		{
			dhcpRangeStart.disabled = true;
			dhcpRangeEnd.disabled = true;
			//ipMask.disabled = true;//LGD_FOR_TR098
			ulTime.disabled = true;
			uServerIp.disabled = true;
			dhcplanInfo.style.display = 'block';
		}
		else if(uDhcpType[1].checked  == true)
		{
			dhcpRangeStart.disabled = false;
			dhcpRangeEnd.disabled = false;
			//ipMask.disabled = false;//LGD_FOR_TR098
			ulTime.disabled = false;
			uServerIp.disabled = true;
			dhcplanInfo.style.display = 'block';
		}
		else if(uDhcpType[2].checked  == true)
		{
			dhcpRangeStart.disabled = true;
			dhcpRangeEnd.disabled = true;
			//ipMask.disabled = true;//LGD_FOR_TR098
			ulTime.disabled = true;
			uServerIp.disabled = true;
			dhcplanInfo.style.display = 'none';
		}
		else if(uDhcpType[3].checked  == true)
		{
			dhcpRangeStart.disabled = true;
			dhcpRangeEnd.disabled = true;
			//ipMask.disabled = true;//LGD_FOR_TR098
			ulTime.disabled = true;
			uServerIp.disabled = false;
			dhcplanInfo.style.display = 'block';
		}else{
			if(autoDhcp_enable){
				if(uDhcpType[4].checked  == true)
				{
					dhcpRangeStart.disabled = false;
					dhcpRangeEnd.disabled = false;
					//ipMask.disabled = true;//LGD_FOR_TR098
					ulTime.disabled = false;
					uServerIp.disabled = true;
					dhcplanInfo.style.display = 'block';
				}  
			}
		}
	}
}

function popUpWindow(URLStr, left, top, width, height)
{
	if(popUpWin)
	{
		if(!popUpWin.closed) popUpWin.close();
	}
	popUpWin = open(URLStr, "popUpWin", "toolbar=yes,location=no,directories=no,status=no,menubar=yes,scrollbars=yes,resizable=yes,copyhistory=yes,width="+width+",height="+height+",left="+left+", top="+top+",screenX="+left+",screenY="+top+"");
}

function dhcpDevice()
{
	var loc = "net_dhcpdevice.asp";
	var code = "location=\"" + loc + "\"";
	eval(code);
}

function isSameSubNet(lan1Ip, lan1Mask, lan2Ip, lan2Mask)
{
	var count = 0;

	lan1a = lan1Ip.split(".");
	lan1m = lan1Mask.split(".");
	lan2a = lan2Ip.split(".");
	lan2m = lan2Mask.split(".");

	for (i = 0; i < 4; i++)
	{
		l1a_n = parseInt(lan1a[i]);
		l1m_n = parseInt(lan1m[i]);
		l2a_n = parseInt(lan2a[i]);
		l2m_n = parseInt(lan2m[i]);
		if ((l1a_n & l1m_n) == (l2a_n & l2m_n))
			count++;
	}
	if (count == 4)
		return true;
	else
		return false;
}

/********************************************************************
**          on document submit
********************************************************************/

function on_submit(reboot)
{
	if(reboot)
	{
		var loc = "mgm_dev_reboot.asp";
		var code = "location.assign(\"" + loc + "\")";
		eval(code);
	}
	else
	{
		with ( document.forms[0] )
		{
			if ( sji_checkvip(uIp.value) == false )
			{
				uIp.focus();
				alert("IP地址 \"" + uIp.value + "\" 是无效的IP地址.");
				return;
			}
			else if( isMulticastIp(uIp.value) == true )
			{
				uServerIp.focus();
				alert("DHCP服务器IP地址 \"" + uIp.value + "\" 是无效的IP地址.");
				return;
			}

			if ( sji_checkmask(uMask.value) == false )
			{
				uMask.focus();
				alert("子网掩码 \"" + uMask.value + "\" 是无效的子网掩码.");
				return;
			}
			if(dnsTrap_enable)
			{
				if( sji_checkhostname(dnstrap.value, 1, 30) == false)
				{
					dnstrap.focus();
					alert("Domain name(域名) \"" + dnstrap.value + "\" 是无效的Domain name(域名).");
					return;
				}
			}
			
			if ( uDhcpType[1].checked == true )
			{
				/*
				//LGD_FOR_TR098
				if ( sji_checkmask(ipMask.value) == false )
				{
					ipMask.focus();
					alert("DHCP 子网掩码 \"" + ipMask.value + "\" 是无效的子网掩码.");
					return;
				}
				*/

				if (sji_checkvip(dhcpRangeStart.value) == false || !(isSameSubNet(uIp.value, uMask.value, dhcpRangeStart.value, uMask.value)))
				{
					dhcpRangeStart.focus();
					alert("初始IP地址\"" + dhcpRangeStart.value + "\"是无效IP地址.");
					return;
				}
				if ( sji_checkvip(dhcpRangeEnd.value) == false || !(isSameSubNet(uIp.value, uMask.value, dhcpRangeEnd.value, uMask.value)))
				{
					dhcpRangeEnd.focus();
					alert("终止IP地址\"" + dhcpRangeEnd.value + "\"是无效IP地址.");
					return;
				}
				if (sji_ipcmp(dhcpRangeStart.value, dhcpRangeEnd.value) > 0)
				{
					alert("终止IP地址必须等于或大于初始IP地址.");
					return;
				}
			}
			else if ( uDhcpType[3].checked == true )
			{
				if ( sji_checkvip(uServerIp.value) == false )
				{
					uServerIp.focus();
					alert("DHCP服务器IP地址 \"" + uServerIp.value + "\" 是无效的IP地址.");
					return;
				}else if( isMulticastIp(uServerIp.value) == true )
				{
					uServerIp.focus();
					alert("DHCP服务器IP地址 \"" + uServerIp.value + "\" 是无效的IP地址.");
					return;
				}
			}
			if(old_lan_ip != uIp.value)
				alert("您已经将 IP 地址修改成 \"" + uIp.value + "\"，之后请由此 IP 地址连入路由器。也请记得修改装置的DHCP地址区间，确保其他装置可以顺利联网。");

			postTableEncrypt(document.forms[0].postSecurityFlag, document.dhcpd);
			
			submit();
		}
	}
}


function dnsModeChange()
{
	with ( document.formlanipv4dns )
	{
		var dns_mode =ipv4landnsmode.value;
		
		v4dns_WANConnection.style.display = 'none';	
		v4dns_Staic.style.display = 'none';
		switch(dns_mode){
			case '0': //HGWProxy
					break;
			case '1': //WANConnection
					v4dns_WANConnection.style.display = 'block';
					break;		
			case '2': //Static
					v4dns_Staic.style.display = 'block';
					if(Ipv4Dns1.value == "::") //clear the value
						Ipv4Dns1.value ="";
					if(Ipv4Dns2.value == "::")
						Ipv4Dns2.value ="";

					break;
					
		}
	}

}

//Handle DNSv4 mode
function on_formlanipv4dns_submit(reboot)
{

	with ( document.formlanipv4dns )
	{
	
		if ( ipv4landnsmode.value==3 ){  //static
				if(Ipv4Dns1.value == "" && Ipv4Dns2.value == "" )  //Both DNS setting is NULL
				{
					Ipv4Dns1.focus();
					alert("IPv4　DNS 地址 " + Ipv4Dns1.value + "\" 是无效的IPv4 地址.");
					return false;
				}
				else if (Ipv4Dns1.value != "" || Ipv4Dns2.value != ""){
					if(Ipv4Dns1.value != "" ){

						if( sji_checkvip(Ipv4Dns1.value) == false){
								alert("首选 IPv4 DNS 地址\"" + Ipv4Dns1.value + "\"为无效地址，请重新输入！");
								Ipv4Dns1.focus();
								return false;
						}
					}
					if(Ipv4Dns2.value != "" ){
						if( sji_checkvip(Ipv4Dns2.value) == false){
								alert("备选 IPv4 DNS 地址\"" + Ipv4Dns2.value + "\"为无效地址，请重新输入！");
								Ipv4Dns2.focus();
								return false;
						}
					}
				}
		}	
		postTableEncrypt(document.forms[1].postSecurityFlag, document.formlanipv4dns);
		
		submit();
	}	
}


</script>
</head>
<!-------------------------------------------------------------------------------------->
<!--主页代码-->
	<body topmargin="0" leftmargin="0" marginwidth="0" marginheight="0" alink="#000000" link="#000000" vlink="#000000" onLoad="on_init();">
		<blockquote>
			<DIV align="left" style="padding-left:20px; padding-top:10px">
				<form action=/boaform/formDhcpServer method=POST name="dhcpd">
					<b>局域网(LAN)&nbsp;设置</b><br>
					<br>
					为局域网配置家庭网关IP地址和子网掩码接口。&nbsp;点击"应用"按钮使LAN配置生效。<!--&nbsp; "重启"按钮保存局域网配置数据和重启路由器以使新的配置持久生效。--><br>
					<div id="rstip"><font color="red">提示：如果修改初始或终止IP地址，请确保地址范围包含各种设备的地址区间，否则可能会无法取得IP！</font><br></div>
					<hr align="left" class="sep" size="1" width="90%">
					<div id="dhcplanInfo">
					<table border="0" cellpadding="0" cellspacing="0">
						<tr>
						<td width="150">IP地址:</td>
						<td><input type="text" name="uIp" value=<% getInfo("dhcplan-ip"); %>></td>
						</tr>
						<tr>
						<td>子网掩码:</td>
						<td><input type="text" name="uMask" value=<% getInfo("dhcplan-subnet"); %>></td>
						</tr>
					</table>
					</div>
					<br>
					<div id="dhcpInfo">
					<table border="0" cellpadding="0" cellspacing="0">
						<tr>
						<td colspan="2"><input type="radio" name="uDhcpType" value = "0" onClick="typeClick(this);">&nbsp;&nbsp;禁用DHCP服务器</td>
						</tr>
						<tr>
						<td colspan="2"><input type="radio" name="uDhcpType" value = "1" onClick="typeClick(this);">&nbsp;&nbsp;启用DHCP服务器</td>
						</tr>
						<tr>
						<td>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;初始IP地址:</td>
						<td><input type="text" name="dhcpRangeStart" value=<% getInfo("lan-dhcpRangeStart"); %>></td>
						</tr>
						<tr>
						<td>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;终止IP地址:</td>
						<td><input type="text" name="dhcpRangeEnd" value=<% getInfo("lan-dhcpRangeEnd"); %>></td>
						</tr>
<!--
						<tr>
						<td>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;子网掩码:</td>
						<td><input type="text" name="ipMask"></td>
						<td><input type="hidden" name="ipMask"></td>
						</tr>
-->
						<tr>
						<td>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;延续时间:</td>
						<td><select size="1" name="ulTime">
						<option value="60">一分钟</option>
						<option value="3600">一小时</option>
						<option  value="86400" >一天</option>
						<option value="604800">一周</option>
						</select>
						</td>
						</tr>
						<tr id="dhcpClient" style="display:none">
						<td colspan="2"><input type="radio" name="uDhcpType" value = "3" onClick="typeClick(this);">&nbsp;&nbsp;启用DHCP Client</td>
						</tr>
					</table>
					</div>

					<div id="relayInfo">
					<table border="0" cellpadding="0" cellspacing="0">
						<tr>
						<td colspan="2"><input type="radio" name="uDhcpType" value = "2" onClick="typeClick(this)">&nbsp;&nbsp;启用DHCP服务器中继</td>
						</tr>
						<tr>
						<td>&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;DHCP服务器IP地址:&nbsp;&nbsp;</td>
						<td><input type="text" name="uServerIp" value=<% getInfo("wan-dhcps"); %>></td>
						</tr>
						<script>
						show_autodhcp();
						</script>
					</table>
					</div>
					<br>
					<script>
						show_dnstrap();
					</script>
<!--
					<b>&nbsp;&nbsp;预留IP地址</b><br>
					<br>
					&nbsp;&nbsp;选择"编辑预留IP地址列表" 来配置预留IP地址列表。<br>
					&nbsp;&nbsp;注意1:最多预留10个ip地址和特殊的mac。 <br>
					&nbsp;&nbsp;注意2:当新增加了一个预留IP，必须重启设备使配置生效。<br>
					<br>
-->
					<table border="0" width="520">
						<tr>
						<td>
						<INPUT type="button" class="button" onClick="popUpWindow('net_mopreipaddr.asp',350,350,500,300);" value="编辑预留IP地址列表">&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;
						<!--INPUT type="button" class="button" onClick="dhcpDevice()" value="编辑DHCP地址区间"-->
						</td>
						</tr>
					</table>
					<br>

					<hr align="left" class="sep" size="1" width="90%">
					<br>
					<input type="button" class="button" onClick="on_submit(0);" value="应用">&nbsp; &nbsp; &nbsp; &nbsp;
					<!--<input type="button" class="button" onClick="on_submit(1);" value="重启">-->
					<input type="hidden" name="submit-url" value="/net_dhcpd.asp">
					<input type="hidden" name="postSecurityFlag" value="">
				</form>
			</div>	
		<% showLanDns1(); %>	
				<div>
					<DIV align="left" style="padding-left:20px; padding-top:30px">
				<form action=/boaform/formlanipv4dns method=POST name="formlanipv4dns">  
				   <hr align="left" class="sep" size="1" width="90%">
				   <br>
					<b>局域网(LAN) DNS Server&nbsp;设置</b><br>
					<br>
					
					为局域网配置家庭网关 LAN IPv4 DNS Server。&nbsp;点击"应用"按钮使LAN IPv4 DNS Server配置生效。<br><br>
					<div id="rstip" style="display:none;"><br></div>
					<hr align="left" class="sep" size="1" width="90%">
					<table border="0" cellpadding="0" cellspacing="0">
						<tr>
						<td width="150">LAN侧DNS获取方式</td>
						<td><select name="ipv4landnsmode"  onChange="dnsModeChange()">
  							<option value="0">HGWProxy</option>
							<option value="1">WANConnection</option>
  							<option value="2">Static</option>
							</select></td> 
						</tr>
						<tr><td><div id='v4dns_WANConnection' style="display:none;"> 接口: <select name="ext_if" > <% if_wan_list("rt_dns"); %> </select></div> </td></tr>
						
						
					</table>
					
					<div id='v4dns_Staic' style="display:none;"> 
					<table border="0" cellpadding="0" cellspacing="0">
						<tr nowrap>		
					</tr>
					<tr>
						<td width="150px">首选 IPv4 DNS:</td>
						<td><input type="text" name="Ipv4Dns1" value=<% getInfo("wan-dnsv41"); %>></td>
					</tr>
					<tr>
						<td width="150px">备选 IPv4 DNS:</td>
						<td><input type=text name="Ipv4Dns2" value=<% getInfo("wan-dnsv42"); %>></td>
					</tr>
					</table>
						</div>

					<hr align="left" class="sep" size="1" width="90%">
					<br>
					<input type="button" class="button" onClick="on_formlanipv4dns_submit(0);" value="应用">&nbsp; &nbsp; &nbsp; &nbsp;
					<input type="hidden" value="/net_dhcpd.asp" name="submit-url">
					<input type="hidden" name="postSecurityFlag" value="">
		      </form>    

			</div>	

			<script>
			var ifIdx = <% getInfo("dnsv4-wan-conn"); %>;
			if (ifIdx != 65535)
				document.formlanipv4dns.ext_if.value = ifIdx;
			else
				document.formlanipv4dns.ext_if.selectedIndex = 0;
	
			document.formlanipv4dns.ipv4landnsmode.value=<% getInfo("dnsv4-mode"); %>;
	
			dnsModeChange();
			 </script>
	
			<% showLanDns2(); %>
		</blockquote>
	</body>
<%addHttpNoCache();%>
<script>
	<% initPage("dhcp-mode"); %>

	var lease_time = <% getInfo("lan-dhcpLTime"); %>;

	if(lease_time == 60)
		document.dhcpd.ulTime.selectedIndex = 0;
	else if(lease_time == 3600)
		document.dhcpd.ulTime.selectedIndex = 1;
	else if(lease_time == 86400)
		document.dhcpd.ulTime.selectedIndex = 2;
	else if(lease_time == 604800)
		document.dhcpd.ulTime.selectedIndex = 3;
	else
		document.dhcpd.ulTime.selectedIndex = -1;
</script>
</html>
