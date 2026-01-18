<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0 Transitional//EN">
<HTML>
<HEAD>
<TITLE>中国移动</TITLE>
<META http-equiv=pragma content=no-cache>
<META http-equiv=cache-control content="no-cache, must-revalidate">
<META http-equiv=content-type content="text/html; charset=utf-8">
<META http-equiv=content-script-type content=text/javascript>
<!--系统公共css-->
<link rel="stylesheet" type="text/css" href="/style/default.css">
<link rel="stylesheet" type="text/css" href="/style/backgroup_style.css">
<!--系统公共脚本-->
<SCRIPT language="javascript" src="common.js"></SCRIPT>
<SCRIPT language="javascript" type="text/javascript">

/********************************************************************
**          on document load
********************************************************************/
var cgi = new Object();
<%initOpmode();%>

var isRepeaterSupport = <% checkWrite("isRepeaterSupport"); %>; 
var opmode = <% checkWrite("Internet OP Mode"); %>;

function opmodeSelCheck() 
{	
	if(opmode == 0){
		document.Internetmode.opmode[0].checked = true;
		document.Internetmode.opmode[1].checked = false;
		if(isRepeaterSupport==1)
			document.Internetmode.opmode[2].checked = false;
	}else if(opmode ==1){
		document.Internetmode.opmode[0].checked = false;
		document.Internetmode.opmode[1].checked = true;	
		if(isRepeaterSupport==1)
			document.Internetmode.opmode[2].checked = false;
	}else if(isRepeaterSupport==1 && opmode ==3){
		document.Internetmode.opmode[0].checked = false;
		document.Internetmode.opmode[1].checked = false;
		document.Internetmode.opmode[2].checked = true;
	}
	
	return true;
}

function enabledgateway()
{
	document.Internetmode.opmode[0].checked = true;
	document.Internetmode.opmode.value=0;
	// OP_MODE=0,gateway=enabled
}

function enabledbridge()
{
	document.Internetmode.opmode[1].checked = true;
	document.Internetmode.opmode.value=1;
	//OP_MODE=1,bridge=enabled
}

function enabledrepeater()
{
	document.Internetmode.opmode[2].checked = true;
	document.Internetmode.opmode.value=3;
	//OP_MODE=3,repeater=enbaled
}

var time=25;
function countDown_start(){	
	time--;
	if(time >= 0){
		document.cntdown_frm.cntdwn_time.value = time;
		document.cntdown_frm.cntdwn_text.value = '设备配置中，请稍等...';
		setTimeout("countDown_start()", 1000);
	}	
	if(time == 0){
		window.location.reload();
	}
}


function countDown(){
 	document.getElementById('opmode_div').style.display = 'none';
	document.getElementById('cntdown_div').style.display = 'block';
	countDown_start();
}

function on_submit()
{	
	if(document.Internetmode.opmode.value == opmode){
		return false;
	}
	postTableEncrypt(document.Internetmode.postSecurityFlag, document.Internetmode);
	document.Internetmode.submit();	

	countDown();
	return true;	
}

function on_init()
{
	sji_docinit(document, cgi);
	opmodeSelCheck();
}
</script>
</head>

<!-------------------------------------------------------------------------------------->
<!--主页代码-->
<body topmargin="0" leftmargin="0" marginwidth="0" marginheight="0" alink="#000000" link="#000000" vlink="#000000" onLoad="on_init();">
<blockquote>
	<DIV id="opmode_div" align="left" style="padding-left:20px; padding-top:10px">
		<form action=/boaform/admin/formInternetMode method=POST name="Internetmode" target="targetIfr">	
			<b>操作模式</b><br>
			<br>
			<hr align="left" class="sep" size="1" width="90%">
			<div id="opmode">
				<table border="0" cellpadding="0" cellspacing="0">
					<tr>
					<td colspan="2"><input type="radio" name="opmode" value = "0" id="opmode" onClick="enabledgateway();">&nbsp;&nbsp;网关模式</td>
					</tr>
					
					<tr>
					<td colspan="2"><input type="radio" name="opmode" value = "1" id="opmode" onClick="enabledbridge();">&nbsp;&nbsp;桥接模式</td>
					</tr>	

					<script>
					if(isRepeaterSupport==1)
					{
						document.write('<tr>');
						document.write('<td colspan="2"><input type="radio" name="opmode" value = "3" id="opmode" onClick="enabledrepeater();">&nbsp;&nbsp;中继模式</td>');
						document.write('</tr>');
					}
					</script>
				</table>
			</div>	
			<br>
			<hr align="left" class="sep" size="1" width="90%">
			
			<br>
			<input onclick="on_submit();" name="opmodeSave" value="应用" type="button">&nbsp; &nbsp; &nbsp; &nbsp;
			<input type="hidden" name="opmodeApply" value="1">
			<input type="hidden" name="submit-url" value="/opmode.asp">
			<input type="hidden" name="postSecurityFlag" value="">
		</form>
	</div>

	<div id="cntdown_div" align="left" style="display:none; color:red" bgcolor=white>
	<form name=cntdown_frm><b>
	<font color=red>
	<input type=text name="cntdwn_text" size=40 id="cntdwn_text">
	<input type=text name="cntdwn_time" size=5 id="cntdwn_time">
	</font>
	</form>
	</div>

	<iframe name="targetIfr" style="display:none"></iframe>

</blockquote>
</body>
<%addHttpNoCache();%>
</html>
