<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<!--系统默认模板-->
<HTML>
<HEAD>
<TITLE>Wan Mode Switch</TITLE>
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
var pon_mode = <% checkWrite("wan_link_mode"); %>;
var lan_port = <% checkWrite("wan_logic_port"); %>;

function initWanMode()
{
	document.formWanMode.wan_mode[pon_mode].checked = true;
	if(document.formWanMode.wan_mode[0].checked == true){
		document.getElementById("lanPort").style.display = "block";
		document.formWanMode.wan_port[lan_port].checked = true;
	}
	else{
		document.getElementById("lanPort").style.display = "none";
	}
}

function switchWanMode()
{
	if(document.formWanMode.wan_mode[0].checked == true){
		document.getElementById("lanPort").style.display = "block";
		document.formWanMode.wan_port[lan_port].checked = true;
	}
	else{
		document.getElementById("lanPort").style.display = "none";
	}
}

function wanModeChanged()
{
	if(document.formWanMode.wan_mode[pon_mode].checked == false)
		return true;
	if(document.formWanMode.wan_mode[0].checked == true){
		if(document.formWanMode.wan_port[lan_port].checked == false)
			return true;
	}
	return false;
}

function on_submit()
{
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
	if(wanModeChanged()){
		if(confirm("更改WAN上行模式，系统将会重启，是否继续？")){
			return true;
		}
		else
			return false;
	}
	return false;
}
</SCRIPT>
</head>

<body topmargin="0" leftmargin="0" marginwidth="0" marginheight="0" alink="#000000" link="#000000" vlink="#000000">
<blockquote>
<DIV align="left" style="padding-left:20px; padding-top:5px">
<form action=/boaform/formSwitchWanMode method=POST name=formWanMode>

<table  width=500>
<div class="tip" style="width:90% ">
	<b>WAN上行模式</b><br>
</div>
<div><hr size=1 noshade align=top></div>
<div>
	<div><font size=2>更改WAN上行模式：</div>
	<div><input type="radio" name=wan_mode value=0 onClick=switchWanMode()>LAN上行</div>
	<div><input type="radio" name=wan_mode value=1 onClick=switchWanMode()>GPON模式</div>
	<div><input type="radio" name=wan_mode value=2 onClick=switchWanMode()>EPON模式</div>
</div>
<br>
<div id="lanPort">
	<div><font size=2>选择一个LAN口作为WAN口：</div>
	<div><input type="radio" name=wan_port value=0 >LAN1</div>
	<div><input type="radio" name=wan_port value=1 >LAN2</div>
	<div><input type="radio" name=wan_port value=2 >LAN3</div>
	<div><input type="radio" name=wan_port value=3 >LAN4</div>
</div>
<div><hr size=1 noshade align=top></div>
<div>
  <div><input class="btnsaveup" type="submit" value="保存/应用"  onClick="return on_submit()"></div>
  <div><input type="hidden" value="/switch_wan_mode.asp" name="submit-url"></div>
  <div><input type="hidden" name="postSecurityFlag" value=""></div>
</div>
</table>

</form>

<script>
initWanMode();
</script>

</DIV>
</blockquote>
</body>
</html>
