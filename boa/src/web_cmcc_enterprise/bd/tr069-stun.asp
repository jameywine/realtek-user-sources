<html>
<head>
<title>TR-069 stun settings</title>
<meta http-equiv="Content-Type" content="text/html" charset="utf-8">
<meta http-equiv=content-script-type content=text/javascript>
<script type="text/javascript" src="../js/common.js"></script>

<SCRIPT>

function resetClick()
{
   document.tr069.reset;
}

function StunSel() {
	if ( document.tr069.stun_enable[0].checked ) {
		disableTextField(document.tr069.stunsvraddr);
		disableTextField(document.tr069.stunsvrport);
		disableTextField(document.tr069.stunsvruname);
		disableTextField(document.tr069.stunsvrupasswd);
	} else {
		enableTextField(document.tr069.stunsvraddr);
		enableTextField(document.tr069.stunsvrport);
		enableTextField(document.tr069.stunsvruname);
		enableTextField(document.tr069.stunsvrupasswd);
	}
}

function saveChanges(obj)
{
  if (document.tr069.stun_enable[1].checked) 
  {
	if ( document.tr069.stunsvraddr.value=="") {
		alert("Please input stun server address.");
		document.tr069.stunsvraddr.focus();
		return false;
	}
	if ( document.tr069.stunsvrport.value=="") {
		alert("Please input stun server port.");
		document.tr069.stunsvrport.focus();
		return false;
	}
	if ( document.tr069.stunsvruname.value=="") {
		alert("Please input stun server user name.");
		document.tr069.stunsvruname.focus();
		return false;
	}
	if ( document.tr069.stunsvrupasswd.value=="") {
		alert("Please input stun server user password.");
		document.tr069.stunsvrupasswd.focus();
		return false;
	}
  }
  if (checkString(document.tr069.stunsvraddr.value) == 0) {
	alert('Invalid STUN Server address.');
	document.tr069.stunsvraddr.focus();
	return false;
  }
  if (checkString(document.tr069.stunsvrport.value) == 0) {
	alert('Invalid STUN Server port.');
	document.tr069.stunsvrport.focus();
	return false;
  }
  if (checkString(document.tr069.stunsvruname.value) == 0) {
	alert('Invalid STUN Server user name.');
	document.tr069.stunsvruname.focus();
	return false;
  }
  if (checkString(document.tr069.stunsvrupasswd.value) == 0) {
	alert('Invalid STUN Server user password.');
	document.tr069.stunsvrupasswd.focus();
	return false;
  }

  obj.isclick = 1;
  postTableEncrypt(document.tr069.postSecurityFlag, document.tr069);
  return true;
}

function on_submit(obj)
{
	obj.isclick = 1;
	postTableEncrypt(document.tr069_acl.postSecurityFlag, document.tr069_acl);
	return true;
}
</SCRIPT>
</head>

<body>
<form action=/boaform/formTR069ConfigStun method=POST name="tr069">

<div id="TR111_STUN">
<div class="column clearfix">
	<div class="column_title">
		<div class="column_title_left"></div>
		<p><font size=5><b>Stun Settings:</b></p>
		<div class="column_title_right"></div>
	</div>
</div>
<div class="data_common">
<table>
  <tr>
	<td width="30%"><font size=3><b>Stun: </b></td>
	<td width="70%"><font size=3>
	<input type="radio" name=stun_enable value=0 <% checkWrite("stun-0"); %> onClick="return StunSel()">Disable:&nbsp;&nbsp;
	<input type="radio" name=stun_enable value=1 <% checkWrite("stun-1"); %> onClick="return StunSel()">Enable:</font></td>
  </tr>
  <tr>
	<td width="30%"><font size=3><b>Stun Server Address:</b></td>
	<td width="70%"><input type="text" name="stunsvraddr" size="32" maxlength="256" <% checkWrite("tr069-stun"); %> value=<% getInfo("stunsvr-addr"); %>></td>
  </tr>
  <tr>
        <td width="30%"><font size=3><b>Stun Server Port:</b></td>
        <td width="70%"><input type="text" name="stunsvrport" size="32" maxlength="5" <% checkWrite("tr069-stun"); %> value=<% getInfo("stunsvr-port"); %>></td>
  </tr>
  <tr>
	<td width="30%"><font size=3><b>Stun Server Username:</b></td>
	<td width="70%"><input type="text" name="stunsvruname" size="32" maxlength="256" <% checkWrite("tr069-stun"); %> value=<% getInfo("stunsvr-uname"); %>></td>
  </tr>
  <tr>
        <td width="30%"><font size=3><b>Stun Server Password:</b></td>
        <td width="70%"><input type="text" name="stunsvrupasswd" size="32" maxlength="256" <% checkWrite("tr069-stun"); %> value=<% getInfo("stunsvr-upasswd"); %>></td>
  </tr>
  </tr>
</table>
</div>
</div> <!-- End TR111_STUN div -->
<div class="btn_ctl">
	<input class="link_bg" type="submit" value="Save" name="save" onClick="return saveChanges(this)">&nbsp;&nbsp;
	<input class="link_bg" type="reset" value="Cancel" name="reset" onClick="resetClick()">
	<input type="hidden" value="/bd/tr069-stun.asp" name="submit-url">
	<input type="hidden" name="postSecurityFlag" value="">
</div>
</form>
<script>
	<% initPage("tr069Config"); %>
</script>
<br><br>
</body>
</html>
