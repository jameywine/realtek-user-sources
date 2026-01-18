<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<!--系统默认模板-->
<HTML>
<HEAD>
<TITLE>写入等级设置</TITLE>
<META http-equiv=pragma content=no-cache>
<META http-equiv=cache-control content="no-cache, must-revalidate">
<META http-equiv=content-type content="text/html; charset=utf-8">
<META http-equiv=content-script-type content=text/javascript>
<!--系统公共css-->
<STYLE type=text/css>
<%addHttpstyle();%>
</STYLE>
<!--系统公共脚本-->
<SCRIPT language="javascript" src="common.js"></SCRIPT>
<SCRIPT language="javascript" type="text/javascript">

var cgi = new Object();
<%init_dhcp_device_page();%>

var lease_index = 
{
	LEASE_NULL:-1,
	LEASE_ONE_MINUTE:0,
	LEASE_ONE_HOUR:1,
	LEASE_ONE_DAY:2,
	LEASE_THREE_DAY:3,
	LEASE_ONE_WEEK:4
};

var pc_lease_time = <% getInfo("pcTime"); %>;
var cmr_lease_time = <% getInfo("cmrTime"); %>;
var stb_lease_time = <% getInfo("stbTime"); %>;
var phone_lease_time = <% getInfo("phoneTime"); %>;
/********************************************************************
**          on document load
********************************************************************/

function on_init()
{
	sji_docinit(document, cgi);

	document.devicePool.pcTime.selectedIndex = selectLeaseIndex(pc_lease_time);
	document.devicePool.cmrTime.selectedIndex = selectLeaseIndex(cmr_lease_time);
	document.devicePool.stbTime.selectedIndex = selectLeaseIndex(stb_lease_time);
	document.devicePool.phoneTime.selectedIndex = selectLeaseIndex(phone_lease_time);
}

/********************************************************************
**          on document submit
********************************************************************/

function on_submit()
{
	with ( document.forms[0] )
	{
		if(pc_pool_exist==1)
		{
			if ( sji_checkvip(pcRangeStart.value) == false )
			{
				alert("地址 \"" + pcRangeStart.value + "\" 是无效IP地址.");
				return;
			}
			if ( sji_checkvip(pcRangeEnd.value) == false )
			{
				alert("地址 \"" + pcRangeEnd.value + "\" 是无效IP地址.");
				return;
			}
		}
		else
		{
			if(!(document.devicePool.pcRangeStart.value=="" && document.devicePool.pcRangeEnd.value==""))
			{
				if ( sji_checkvip(pcRangeStart.value) == false )
				{
					alert("地址 \"" + pcRangeStart.value + "\" 是无效IP地址.");
					return;
				}
				if ( sji_checkvip(pcRangeEnd.value) == false )
				{
					alert("地址 \"" + pcRangeEnd.value + "\" 是无效IP地址.");
					return;
				}
			}
		}
		if(camera_pool_exist==1)
		{
			if ( sji_checkvip(cmrRangeStart.value) == false )
			{
				alert("地址 \"" + cmrRangeStart.value + "\" 是无效IP地址.");
				return;
			}
			if ( sji_checkvip(cmrRangeEnd.value) == false )
			{
				alert("地址 \"" + cmrRangeEnd.value + "\" 是无效IP地址.");
				return;
			}
		}
		else
		{
			if(!(document.devicePool.cmrRangeStart.value=="" && document.devicePool.cmrRangeEnd.value==""))
			{
				if ( sji_checkvip(cmrRangeStart.value) == false )
				{
					alert("地址 \"" + cmrRangeStart.value + "\" 是无效IP地址.");
					return;
				}
				if ( sji_checkvip(cmrRangeEnd.value) == false )
				{
					alert("地址 \"" + cmrRangeEnd.value + "\" 是无效IP地址.");
					return;
				}
			}
		}
		if(stb_pool_exist==1)
		{
			if ( sji_checkvip(stbRangeStart.value) == false )
			{
				alert("地址 \"" + stbRangeStart.value + "\" 是无效IP地址.");
				return;
			}
			if ( sji_checkvip(stbRangeEnd.value) == false )
			{
				alert("地址 \"" + stbRangeEnd.value + "\" 是无效IP地址.");
				return;
			}
		}
		else
		{
			if(!(document.devicePool.stbRangeStart.value=="" && document.devicePool.stbRangeEnd.value==""))
			{
				if ( sji_checkvip(stbRangeStart.value) == false )
				{
					alert("地址 \"" + stbRangeStart.value + "\" 是无效IP地址.");
					return;
				}
				if ( sji_checkvip(stbRangeEnd.value) == false )
				{
					alert("地址 \"" + stbRangeEnd.value + "\" 是无效IP地址.");
					return;
				}
			}
		}
		if(phone_pool_exist == 1)
		{
			if ( sji_checkvip(phoneRangeStart.value) == false )
			{
				alert("地址 \"" + phoneRangeStart.value + "\" 是无效IP地址.");
				return;
			}
			if ( sji_checkvip(phoneRangeEnd.value) == false )
			{
				alert("地址 \"" + phoneRangeEnd.value + "\" 是无效IP地址.");
				return;
			}
		}
		else
		{
			if(!(document.devicePool.phoneRangeStart.value=="" && document.devicePool.phoneRangeEnd.value==""))
			{
				if ( sji_checkvip(phoneRangeStart.value) == false )
				{
					alert("地址 \"" + phoneRangeStart.value + "\" 是无效IP地址.");
					return;
				}
				if ( sji_checkvip(phoneRangeEnd.value) == false )
				{
					alert("地址 \"" + phoneRangeEnd.value + "\" 是无效IP地址.");
					return;
				}
			}
		}
		postTableEncrypt(document.forms[0].postSecurityFlag, document.devicePool);

		submit();
	}
}

function selectLeaseIndex(lease_time)
{

	if(lease_time == 60)
		return lease_index.LEASE_ONE_MINUTE;
	else if(lease_time == 3600)
		return lease_index.LEASE_ONE_HOUR;
	else if(lease_time == 86400)
		return lease_index.LEASE_ONE_DAY;
	else if(lease_time == 259200)
		return lease_index.LEASE_THREE_DAY;
	else if(lease_time == 604800)
		return lease_index.LEASE_ONE_WEEK;
	else
		return lease_index.LEASE_NULL;
}

function on_back()
{
	var loc = "net_dhcpd.asp";
	var code = "location=\"" + loc + "\"";
	eval(code);
}

</SCRIPT>
</HEAD>
	<body topmargin="0" leftmargin="0" marginwidth="0" marginheight="0" alink="#000000" link="#000000" vlink="#000000" onLoad="on_init()">
		<blockquote>
			<DIV align="left" style="padding-left:20px; padding-top:10px">
				<form action=/boaform/formIpRange method= "post" name="devicePool">
					<b><font color="white">DHCP地址区间设置及与设备类型的映射</font></b><br>
					<div id="rstip" style="display:none;"><font color="red">提示：本页面的设置，需要重启路由器才能生效！</font><br></div>
					<table class="flat" border="1" cellpadding="0" cellspacing="0">
						<tr>
						<td class="hd" width="150"><font color="white">PC起始地址:</font></td>
						<!--<td><input type="text" name="pcRangeStart" ></td>-->
						<td><input type="text" name="pcRangeStart" value=<% getInfo("pcRangeStart"); %>></td>
						</tr>
						<tr>
						<td class="hd"><font color="white">PC终止地址:</font></td>
						<!--<td><input type="text" name="pcRangeEnd"></td>-->
						<td><input type="text" name="pcRangeEnd" value=<% getInfo("pcRangeEnd"); %>></td>
						</tr>
						<tr>
						<td class="hd" width="150"><font color="white">租期:</font></td>
						<td><select size="1" name="pcTime" style="min-width:150px;">
						<option value="60">一分钟</option>
						<option value="3600">一小时</option>
						<option  value="86400" >一天</option>
						<option  value="259200" >三天</option>
						<option value="604800">一周</option>
						</select>
						</td>
						</tr>
						<tr>
						<td colspan="2">&nbsp;</td>
						</tr>
						<tr>
						<td class="hd"><font color="white">摄像头起始地址:</font></td>
						<!--<td><input type="text" name="cmrRangeStart" ></td>-->
						<td><input type="text" name="cmrRangeStart" value=<% getInfo("cmrRangeStart"); %>></td>
						</tr>
						<tr>
						<td class="hd"><font color="white">摄像头终止地址:</font></td>
						<!--<td><input type="text" name="cmrRangeEnd"></td>-->
						<td><input type="text" name="cmrRangeEnd" value=<% getInfo("cmrRangeEnd"); %>></td>
						</tr>
						<tr>
						<td class="hd" width="150"><font color="white">租期:</font></td>
						<td><select size="1" name="cmrTime" style="min-width:150px;">
						<option value="60">一分钟</option>
						<option value="3600">一小时</option>
						<option  value="86400" >一天</option>
						<option  value="259200" >三天</option>
						<option value="604800">一周</option>
						</select>
						</td>
						</tr>
						<tr>
						<td colspan="2">&nbsp;</td>
						</tr>
						<tr>
						<td class="hd"><font color="white">机顶盒起始地址:</font></td>
						<!--<td><input type="text" name="stbRangeStart" ></td>-->
						<td><input type="text" name="stbRangeStart" value=<% getInfo("stbRangeStart"); %>></td>
						</tr>
						<tr>
						<td class="hd"><font color="white">机顶盒终止地址:</font></td>
						<!--<td><input type="text" name="stbRangeEnd"></td>-->
						<td><input type="text" name="stbRangeEnd" value=<% getInfo("stbRangeEnd"); %>></td>
						</tr>
						<tr>
						<td class="hd" width="150"><font color="white">租期:</font></td>
						<td><select size="1" name="stbTime" style="min-width:150px;">
						<option value="60">一分钟</option>
						<option value="3600">一小时</option>
						<option  value="86400" >一天</option>
						<option  value="259200" >三天</option>
						<option value="604800">一周</option>
						</select>
						</td>
						</tr>
						<tr>
						<td colspan="2">&nbsp;</td>
						</tr>
						<tr>
						<td class="hd"><font color="white">MVT起始地址:</font></td>
						<!--<td><input type="text" name="phoneRangeStart" ></td>-->
						<td><input type="text" name="phoneRangeStart" value=<% getInfo("phoneRangeStart"); %>></td>
						</tr>
						<tr>
						<td class="hd"><font color="white">MVT终止地址:</font></td>
						<!--<td><input type="text" name="phoneRangeEnd"></td>-->
						<td><input type="text" name="phoneRangeEnd" value=<% getInfo("phoneRangeEnd"); %>></td>
						</tr>
						<tr>
						<td class="hd" width="150"><font color="white">租期:</font></td>
						<td><select size="1" name="phoneTime" style="min-width:150px;">
						<option value="60">一分钟</option>
						<option value="3600">一小时</option>
						<option  value="86400" >一天</option>
						<option  value="259200" >三天</option>
						<option value="604800">一周</option>
						</select>
						</td>
						</tr>
					</table>
					<br>
					&nbsp;
					<!--<input type="button" class="btndeleup" onClick="on_back()" value="后退">-->
					<input type="button" class="button" onClick="on_back()" value="后退">
					&nbsp; &nbsp; &nbsp;
					<!--<input type="button" class="btnsaveup" onClick="on_submit()" value="应用">-->
					<input type="button" class="button" onClick="on_submit()" value="应用">
					<input type="hidden" name="submit-url" value="">
					<input type="hidden" name="postSecurityFlag" value="">
				</form>
			</DIV>
		</blockquote>
	</body>
<%addHttpNoCache();%>
</html>
