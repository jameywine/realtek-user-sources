<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<!--系统默认模板-->
<HTML>
<HEAD>
<TITLE>Bridge连接</TITLE>
<META http-equiv=pragma content=no-cache>
<META http-equiv=cache-control content="no-cache, must-revalidate">
<META http-equiv=content-type content="text/html; charset=utf-8">
<META http-equiv=content-script-type content=text/javascript>
<!--系统公共css-->
<STYLE type=text/css>
@import url(/style/default.css);
</STYLE>
<style>
TABLE{width:320px;}
TR{height:16px;}
SELECT {width:150px;}
</style>
<!--系统公共脚本-->
<SCRIPT language="javascript" src="common.js"></SCRIPT>
<script type="text/javascript" src="base64_code.js"></script>
<SCRIPT language="javascript" type="text/javascript">
var doubleclick = 0;
var lkmode = new Array("Bridge");
var apmode = new Array("Other");
var md802ps = new Array("(无)", "0", "1", "2", "3", "4", "5", "6", "7");
//<% initPageEth2(); %>
//<% initVlanRange(); %>
var opts = new Array(new Array("lkmode", lkmode), 
	new Array("applicationtype", apmode), new Array("vprio", md802ps));

var curlink = null;
var cgi = new Object();
var links = new Array();
var lan_interface_num = <% checkWrite("lan_interface_num"); %>;
var wlan_interface_num = <% checkWrite("wlan_interface_num"); %>;
//var wlan_interface_change = <%checkWrite("wlan_interface_change"); %>;
with(links){ <% initPageBr(); %>}

//if province_8021pcustom_enable = 1, set default vprio value by prio 
function set_default_vprio_value()
{
	with ( document.forms[0] ) 
	{
		var lk = lkname.value;
		
		if(vlan.checked == true && province_8021pcustom_enable == 1){
			if(applicationtype.options[applicationtype.selectedIndex].text.search("Other")!=-1){
				//Other wan
				vprio.value=prio[2];
			}
			
		}
	}
}


function on_linkchange(itlk)
{
	with ( document.forms[0] ) 
	{
		if(itlk == null)
		{
			//select
			lkmode.value = vprio.value = 0;
			applicationtype.value = 0;

			//checkbox array
			for(var i = 0; i < lan_interface_num; i ++) chkpt[i].checked = false;

			// Mason Yu:20110524 ipv6 setting.			
			if(<%checkWrite("IPv6Show");%>) {
				if(lkmode.value == 0) {
					IpProtocolType.value = 1;
				} else {
					IpProtocolType.value = 3;
				}
			}
			
		}
		else
		{
			sji_onchanged(document, itlk);
			
			//select
			lkmode.value = itlk.cmode >= 1 ? 1 : 0;
			
			//checkbox array
			var ptmap = itlk.itfGroup;
			/*if(wlan_interface_change)
			{
				var mask=0, mask_wlan0=0, mask_wlan1=0;
				for(var idx=0; idx<wlan_interface_num; idx++)
					mask |= (1<<idx);
				mask_wlan0 = (mask<<4);
				mask_wlan1 = (mask_wlan0<<wlan_interface_num);
				var tmp = ((itlk.itfGroup & mask_wlan0) << wlan_interface_num) | ((itlk.itfGroup & mask_wlan1) >>> wlan_interface_num);
				ptmap = tmp | (itlk.itfGroup & 0xf);
			}*/
			for(var i = 0; i < lan_interface_num; i ++) chkpt[i].checked = (ptmap & (0x1 << i));			

			if(itlk.disableLanDhcp)
				disableLanDhcp.checked = true;
			else
				disableLanDhcp.checked = false;

			if(itlk.iptvwan)
				iptvwan.checked = true;
			else
				iptvwan.checked = false;
		}

		protocolChange2();
		on_ctrlupdate(lkmode);
		on_ctrlupdate(applicationtype);
        if(!document.getElementsByName('vlan')[0].checked)				
        {
            document.getElementsByName('vid')[0].value = 0;		
            document.getElementsByName('vid')[0].disabled = true;                  
            document.getElementsByName('vprio')[0].disabled = true;                
        }  
	}
	
}


function on_ctrlupdate(obj)
{
	with ( document.forms[0] ) 
	{		
		if(obj.name == "lkname")
		{
			var configurable = 1;
			if(configurable)
			{
				for(var i=0; i<document.forms[0].length;i++)
					document.forms[0].elements[i].disabled = false;
			}

			// Mason Yu:20110524 ipv6 setting.				
			if ( !(<%checkWrite("IPv6Show");%>) ||  (lkmode.value == 0))
			{
				document.getElementById('tbprotocol').style.display="none";
			}
			else
			{
				document.getElementById('tbprotocol').style.display="block";
			}
			
			if(obj.value == "new")
			{
				curlink = null;
				on_linkchange(curlink);
			}
			else
			{
				curlink = links[obj.value];
				on_linkchange(curlink);
			}
		}
		else if(obj.name == "lkmode")
		{
			tbiptvwan.style.display = obj.value == 1 ? "none" : "block";
			
			// Mason Yu:20110524 ipv6 setting.			
			if (<%checkWrite("IPv6Show");%>)
			{
				document.getElementById('tbprotocol').style.display="block";		
			}			
			
			var orgapptype;

			var lk = document.forms[0].lkname.value;
			if(lk == "new") {
				if(lkmode.value == 0) 
					IpProtocolType.value = 1;
			}

			if (0 == obj.value)
			{
				if (7 != applicationtype.options.length)
				{
					orgapptype = applicationtype.value;

					// Other option
					applicationtype.options.length = 0;
					applicationtype.options.add(new Option(apmode[0], 0));

					applicationtype.value = orgapptype;
				}
			}
		}
		else if(obj.name == "vlan")
		{
			vid.disabled = !obj.checked;
			set_default_vprio_value();
			vprio.disabled = !obj.checked;
		}
		else if(obj.name == "applicationtype")
		{
			set_default_vprio_value();
		}
		
		//<% initdgwoption(); %>
	}
}

/********************************************************************
**          on document load
********************************************************************/
function on_init()
{
	sji_docinit(document, cgi);	

	for(var i in opts)
	{
		var slit = document.getElementById(opts[i][0]);
		if(typeof slit == "undefined")continue;
		for(var j in opts[i][1])
		{
			slit.options.add(new Option(opts[i][1][j], j));
		}
		slit.selectedIndex = 0;
	}
	with ( document.forms[0] ) 
	{
		for(var k in links)
		{
			var lk = links[k];
			lkname.options.add(new Option(lk.name, k));
		}
		if(links.length > 0)lkname.value = 0;
		on_ctrlupdate(lkname);
		if (cgi.vlan_map != null) {
			for (var i=0; i<lan_interface_num; i++) {
				if (cgi.vlan_map & (0x1 << i))
				chkpt[i].disabled = true;
			}
		}

		protocolChange2();
		on_ctrlupdate(lkname);
	}
}

/********************************************************************
**          on document submit
********************************************************************/
function on_submit(act) 
{
	var tmplst = "";
	with ( document.forms[0] ) 
	{
		action.value = act;
		if(act == "rm")
		{
			if(lkname.value == "new")
			{
				lkname.focus();
				alert("请选择要删除的链接！");
				return;
			}
			tmplst = curlink.name;
		}
		else if(act == "sv")
		{
			if(lkname.value != "new")tmplst = curlink.name;

			if(lkmode.value == 0)
				cmode.value = 0;
			
			//checkbox array
			var ptmap = 0;
			for(var i = 0; i < lan_interface_num; i ++) if(chkpt[i].checked == true) ptmap |= (0x1 << i);
			/*if(wlan_interface_change){
				var mask=0, mask_wlan0=0, mask_wlan1=0;
				for(var idx=0; idx<wlan_interface_num; idx++)
					mask |= (1<<idx);
				mask_wlan0 = (mask<<4);
				mask_wlan1 = (mask_wlan0<<wlan_interface_num);
				var tmp = (((ptmap & mask_wlan0) << wlan_interface_num) | ((ptmap & mask_wlan1) >>> wlan_interface_num));
				ptmap = (tmp | (ptmap & 0xf));
			}*/
			itfGroup.value = ptmap;
		}
		
		form.lst.value = tmplst;
		postTableEncrypt(document.forms[0].postSecurityFlag, document.adsl);
		
		if (doubleclick == 0) {
			doubleclick = 1;
			submit();
		}
	}

}

function protocolChange2()
{
	ipver = document.getElementById('IpProtocolType').value;
}

</SCRIPT>
</HEAD>

<!-------------------------------------------------------------------------------------->
<!--主页代码-->
<body topmargin="0" leftmargin="0" marginwidth="0" marginheight="0" alink="#000000" link="#000000" vlink="#000000" onLoad="on_init();">
	<blockquote>
		<DIV align="left" style="padding-left:20px; padding-top:5px">
			<form id="form" action="/boaform/admin/formBridgeWan" method="post" name="adsl">
				<div class="tip" style="width:90% ">
					<b>Bridge WAN 配置</b><br><br>
					<div id="rstip" style="display:none;"><font color="red">提示：本页面的设置，需要重启路由器才能生效！</font><br></div>
				</div>
				<hr align="left" class="sep" size="1" width="90%">
				<br>
				<table id="tbupmode" cellpadding="0px" cellspacing="2px">
					<tr nowrap><td width="150px">连接名称：</td><td><select id="lkname" name="lkname" onChange="on_ctrlupdate(this)" size="1"><option value="new" selected>新增WAN连接</option></select></td></tr>
				</table>
				<table id="tblkmode" cellpadding="0px" cellspacing="2px">
					<tr nowrap><td width="150px">模式 ：</td><td><select id="lkmode" name="lkmode" onChange="on_ctrlupdate(this)" size="1"></select></td></tr>
				</table>
				
				<!-- Mason Yu:20110524 ipv6 setting -->	
				<div id=tbprotocol style="display:none">
				<table cellpadding="0px" cellspacing="2px">				
					<tr nowrap id=TrIpProtocolType>
						<td width="150px">IP协议版本:</td>
						<td><select id="IpProtocolType" onChange="protocolChange2()" name="IpProtocolType">
							<option value="3" > Ipv4/Ipv6</option>
							<option value="1" > Ipv4</option>
							<option value="2" > Ipv6</option>
							</select>
						</td>
					</tr>
				</table>
				</div>

				<table id="tbvlan" cellpadding="0px" cellspacing="2px">
					<tr class="sep"><td colspan="2"><hr align="left" class="sep" size="1" width="100%"></td></tr>
					<tr nowrap><td width="150px">启用Vlan：</td><td><input type="checkbox" name="vlan" onClick="on_ctrlupdate(this)"></td></tr>
					<tr nowrap><td>Vlan ID：</td><td><input type="text" name="vid" maxlength="4"  size="4" style="width:40px "></td></tr>
					<tr nowrap><td>802.1p：</td><td><select id="vprio" name="vprio" size="1"></select></td></tr>
				</table>

				<table id="tbqos" cellpadding="0px" cellspacing="2px">
					<tr class="sep"><td colspan="2"><hr align="left" class="sep" size="1" width="100%"></td></tr>
					<tr nowrap><td width="150px">服务模式:</td><td><select id="applicationtype" onChange="on_ctrlupdate(this)" name="applicationtype" size="1"></select></td></tr>
					<tr nowrap><td width="150px">关闭LAN侧DHCP：</td><td><input type="checkbox" name="disableLanDhcp"></td></tr>
				</table>

				<table id="tbiptvwan" cellpadding="0px" cellspacing="2px">
					<tr class="sep"><td colspan="2"><hr align="left" class="sep" size="1" width="100%"></td></tr>
					<tr nowrap><td width="150px">IPTV WAN：</td><td><input type="checkbox" name="iptvwan"></td></tr>
				</table>
				<% ShowPortMapping(); %>
				
				<br>
				<div class="tip" id="tbindip" style="width:90% ">
					<tr nowrap><td colspan="2">注: WAN连接之间不能共享绑定端口，最后绑定端口的WAN连接绑定操作将冲掉之前其它WAN连接对该端口的绑定操作！</td></tr>
				</div>
				<br>				
				<hr align="left" class="sep" size="1" width="90%">
				<br>
				<input type="button" class="button" onClick="on_submit('sv');;" value="应用">&nbsp; &nbsp; &nbsp; &nbsp; 
				<input type="button" class="button" onClick="on_submit('rm');" value="删除">&nbsp; &nbsp; &nbsp; &nbsp; 
				<input type="hidden" name="cmode" value="0">
				<input type="hidden" name="ipDhcp" value="0">
				<input type="hidden" name="itfGroup" value="0">
				<input type="hidden" id="lst" name="lst" value="">
				<input type="hidden" id="action" name="action" value="none">
				<input type="hidden" name="submit-url" value="/net_eth_bridge_links.asp">
				<input type="hidden" id="acnameflag" name="acnameflag" value="none">
				<input type="hidden" name="postSecurityFlag" value="">
			</form>
		</DIV>
	</blockquote>
</body>
<%addHttpNoCache();%>
</HTML>
