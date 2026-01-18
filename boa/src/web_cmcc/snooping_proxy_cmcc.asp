<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<!--系统默认模板-->
<HTML>
<HEAD>
<TITLE>IGMP Snooping 配置</TITLE>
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
/*
var cgi = new Object();
<%initPageIgmpSnooping();%>
*/
var mld_proxy_wan = "<% checkWrite("mld_proxy_wan"); %>";

/********************************************************************
**          on document load
********************************************************************/
function on_init()
{
	sji_docinit(document, cgi);
	
}

function show_mld_proxy_wan()
{
	if(mld_proxy_wan==1)
		document.getElementById("mld_proxy_wan_if").style = "";
}

function proxySelection()
{
	if(!document.igmpMldProxy.chkMldProxy.checked)
		document.igmpMldProxy.ext_if.disabled = true;
	else
		document.igmpMldProxy.ext_if.disabled = false;
}

function on_apply(form,obj)
{
	if(form==0)
	{
		if(document.getElementById("chkIgmpSnp").checked==true)
			document.getElementById("snp_igmp").value=1;
		else
			document.getElementById("snp_igmp").value=0;
		if(document.getElementById("chkMldSnp").checked==true)
			document.getElementById("snp_mld").value=1;		
		else
			document.getElementById("snp_mld").value=0;
		obj.isclick=1;
		postTableEncrypt(document.igmpMldSnoop.postSecurityFlag, document.igmpMldSnoop);
		document.getElementById("formSnooping").submit();
	}
	if(form==1)
	{
		if(document.getElementById("chkIgmpProxy").checked==true)
			document.getElementById("igmp_proxy").value=1;
		else
			document.getElementById("igmp_proxy").value=0;
		if(document.getElementById("chkMldProxy").checked==true)
			document.getElementById("mld_proxy").value=1;
		else
			document.getElementById("mld_proxy").value=0;
		obj.isclick=1;
		postTableEncrypt(document.igmpMldProxy.postSecurityFlag, document.igmpMldProxy);
		document.getElementById("formProxy").submit();
	}
}
</SCRIPT>
</HEAD>

<!-------------------------------------------------------------------------------------->
<!--主页代码-->
<body topmargin="0" leftmargin="0" marginwidth="0" marginheight="0" alink="#000000" link="#000000" vlink="#000000" onload="show_mld_proxy_wan()">
	<blockquote>
		<DIV align="left" style="padding-left:20px; padding-top:5px">
			<form id="formSnooping" action=/boaform/formIgmpMldSnooping method=POST name="igmpMldSnoop">
				<b></b><br><br>
				<br><br>
				<table border=0 width="500" cellspacing=4 cellpadding=0>
					<tr>
					<td width=200>启用 IGMP Snooping:</td>
					<td><input type="checkbox" id="chkIgmpSnp"></td>
					</tr>
					<tr>
					<td width=200>启用 MLD Snooping:</td>
					<td><input type="checkbox" id="chkMldSnp"></td>
				</tr></table>
				<br>
				<center><button class="btnsaveup" name="apply" onclick="on_apply(0,this)">应用</button></center>
				<input type="hidden" id="snp_igmp" name="snp_igmp">
				<input type="hidden" id="snp_mld" name="snp_mld">
				<input type="hidden" name="submit-url" value="/snooping_proxy_cmcc.asp">
				<input type="hidden" name="postSecurityFlag" value="">
			<script>
				<% initPage("igmpMldSnooping"); %>	
			</script>			
			</form>
		</DIV>
		
		<br><br>
		<DIV align="left" style="padding-left:20px; padding-top:5px">
			<form id="formProxy" action=/boaform/formIgmpMldProxy method=POST name="igmpMldProxy">
				<b></b><br><br>
				<br><br>
				<table border=0 width="500" cellspacing=4 cellpadding=0>
					<tr>
					<td width=200>启用 IGMP Proxy:</td>
					<td><input type="checkbox" id="chkIgmpProxy"></td>
					</tr>
					<tr>
					<td width=200>启用 MLD Proxy:</td>
					<td><input type="checkbox" id="chkMldProxy"></td>
				</tr>
				</table>
				<br>
				<table id="mld_proxy_wan_if" border=0 width="500" cellspacing=4 cellpadding=0 style="display:none">
					<td>MLD Proxy WAN接口:&nbsp;</td>				
					<td> <select name="ext_if" <%checkWrite("mldproxy0dcmcc"); %>> <% if_wan_list("rtInternetOther"); %> </select> </td>
				</table>
				<center><button class="btnsaveup" name="apply" onclick="on_apply(1,this)">应用</button> </center>
				<input type="hidden" id="igmp_proxy" name="igmp_proxy">
				<input type="hidden" id="mld_proxy" name="mld_proxy">
				<input type="hidden" name="submit-url" value="/snooping_proxy_cmcc.asp">
				<input type="hidden" name="postSecurityFlag" value="">
			<script>
				<% initPage("igmpMldProxy"); %>	
			</script>			
			</form>
		</DIV>
	</blockquote>
<script>
	//initUpnpDisable = document.igmpMldProxy.chkIgmpMldProxy.checked;

	ifIdx = <% getInfo("mldproxy-ext-itf"); %>;
	if (ifIdx != 65535)
		document.igmpMldProxy.ext_if.value = ifIdx;
	else
		document.igmpMldProxy.ext_if.selectedIndex = 0;

	proxySelection();
</script>
</body>
<%addHttpNoCache();%>
</html>
