<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<HTML>
<HEAD>
<TITLE>目的地址转发</TITLE>
<META http-equiv=pragma content=no-cache>
<META http-equiv=cache-control content="no-cache, must-revalidate">
<META http-equiv=content-type content="text/html; charset=gbk">
<META http-equiv=content-script-type content=text/javascript>
<!--系统公共css-->
<STYLE type=text/css>
<%addHttpstyle();%>
</STYLE>
<SCRIPT language="javascript" src="common.js"></SCRIPT>
<script type="text/javascript" src="share.js"></script>
<SCRIPT language="javascript" type="text/javascript">

function compareIP(ipBegin, ipEnd)  
{  
	var temp1;  
	var temp2;    
	temp1 = ipBegin.split(".");  
	temp2 = ipEnd.split(".");     
	for (var i = 0; i < 4; i++)  
	{  
		if (temp1[i]<temp2[i])  
		{  
			return 1;  
		}  
		else if (temp1[i]>temp2[i])  
		{  
			return -1;  
		}  
	}  
	return 0;     
}  

function compareIPv6(ip1, ip2) 
{
	var i;
	var ip1s = ip1.split(":");
	var ip2s = ip2.split(":");
	for (i = 0; i < ip1s.length; i++) {
		if (ip1s[i]=="") {
			if (ip2s[i]=="") {
				continue;
			} else {
				return 1;
			}
		} else {
			if (ip2s[i]=="") {
				return -1;
			} else {
				var value1 = parseInt(ip1s[i], 16);
				var value2 = parseInt(ip2s[i], 16);
				if (value1 < value2) {
					return 1;
				} else if (value1 > value2) {
					return -1;
				} else {
					continue;
				}
			}
		}
	}
	return 0;
}

function btnApply()
{	
	if(form.IPForwardList.value == "")
	{
		alert("目的 IP不能为空！");		
		return false;	
	}
	var i;
	var iprange = form.IPForwardList.value.split(',');
	for(i=0; i<iprange.length; i++)
	{
		var ip = iprange[i].split('-');
		if(ip.length > 2)
		{
			alert("目的IP地址错误！");		
			return false;	
		}
		else if(sji_checkip(ip[0]))
		{
			if(ip.length == 2)
			{
				if( !sji_checkip(ip[1]))
				{
					alert("目的IP地址错误！");		
					return false;	
				}
				if(compareIP(ip[0], ip[1]) == -1)
				{
					alert("目的IP地址错误！");		
					return false;	
				}
				
			}
		}
		else if(isUnicastIpv6Address(ip[0]))
		{
			if(ip.length == 2)
			{
				if(!isUnicastIpv6Address(ip[1]))
				{
					alert("目的IP地址错误！");		
					return false;	
				}
				if(compareIPv6(ip[0], ip[1]) == -1)
				{
					alert("目的IP地址错误！");		
					return false;	
				}				
			}
		}
		else
		{
			alert("目的IP地址错误！");		
			return false;	
		}
	}
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
	form.submit();
}

function RefreshPage()
{
	location.href = document.location.href;
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
}
</SCRIPT>
</head>

<body topmargin="0" leftmargin="0" marginwidth="0" marginheight="0" alink="#000000" link="#000000" vlink="#000000" style="background:#000;color:#fff;">
<blockquote>
<DIV align="left" style="padding-left:20px; padding-top:5px">
<form id="form" action=/boaform/admin/formIPForward method=POST name="ipForward">
	<b>目的IP转发表控制</b><br><br><br>
	<table border="0" cellpadding="0" cellspacing="0" width="100%">
		<tbody>
			<tr>
				<td>连接名称:</td>
				<td>
					<select name="ifIndex" style="width:200px "> <% if_wan_list("rt"); %> </select>
				</td>
			</tr>
			<tr>
				<td>目的 IP:</td>
				<td>
					<input type="text" name="IPForwardList" style="width:200px " maxlength=512>
				</td>
			</tr>
		</tbody>
	</table>
	<p align="center">	
		<input type="button" class="btnsaveup"  id="btnOK" value="确定" onclick="btnApply()" >
		<input type="button" class="btnsaveup" id="btnCancel" value="取消" onclick="RefreshPage()">
		<input type="hidden" name="action" value="ad">	
		<input type="hidden" name="submit-url" value="/ipforward_list.asp">
		<input type="hidden" name="postSecurityFlag" value="">
	</p>
</form>
</blockquote>
</body>
<%addHttpNoCache();%>
</html>
