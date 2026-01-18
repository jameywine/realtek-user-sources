<% SendWebHeadStr();%>
<title>TR-069 <% multilang(LANG_CONFIGURATION); %></title>
<script type="text/javascript" src="base64_code.js"></script>

<SCRIPT>
var acsUsername ="<% getInfo("acs-username"); %>";
var acsPassword = "<% getInfo("acs-password"); %>";
function resetClick()
{
   document.tr069.reset;
}

function periodicSel() {
	if ( document.tr069.enable[0].checked ) {
		disableTextField(document.tr069.interval);
	} else {
		enableTextField(document.tr069.interval);
	}
}

<% TR069ConPageShow("ShowAuthSelFun"); %>

function saveChanges(obj)
{
  if (document.tr069.url.value=="") {
	alert("<% multilang(LANG_ACS_URL_CANNOT_BE_EMPTY); %>");
	document.tr069.url.value = document.tr069.url.defaultValue;
	document.tr069.url.focus();
	return false;
  }

	if (checkString(document.tr069.username.value) == 0) {
		alert("<% multilang(LANG_INVALID_USER_NAME); %>");
		document.tr069.username.focus();
		return false;
	}
	if (checkString(document.tr069.password.value) == 0) {
		alert("<% multilang(LANG_INVALID_PASSWORD); %>");
		document.tr069.password.focus();
		return false;
	}
  if (document.tr069.enable[1].checked) {
	if ( document.tr069.interval.value=="") {
		alert("<% multilang(LANG_PLEASE_INPUT_PERIODIC_INTERVAL_TIME_); %>");
		document.tr069.interval.focus();
		return false;
	}
	if ( validateKey( document.tr069.interval.value ) == 0 ) {
		alert("<% multilang(LANG_INTERVAL_SHOULD_BE_THE_DECIMAL_NUMBER_0_9); %>");
		document.tr069.interval.focus();
		return false;
	}
  }

	if (checkString(document.tr069.conreqname.value) == 0) {
		alert("<% multilang(LANG_INVALID_USER_NAME); %>");
		document.tr069.conreqname.focus();
		return false;
	}
	if (checkString(document.tr069.conreqpw.value) == 0) {
		alert("<% multilang(LANG_INVALID_PASSWORD); %>");
		document.tr069.conreqpw.focus();
		return false;
	}
	if (checkString(document.tr069.conreqpath.value) == 0) {
		alert("<% multilang(LANG_INVALID_PATH); %>");
		document.tr069.conreqpath.focus();
		return false;
	}
  if (document.tr069.conreqport.value=="") {
	alert("<% multilang(LANG_PLEASE_INPUT_THE_PORT_NUMBER_FOR_CONNECTION_REQUEST_); %>");
	document.tr069.conreqport.value = document.tr069.conreqport.defaultValue;
	document.tr069.conreqport.focus();
	return false;
  }
  if ( validateKey( document.tr069.conreqport.value ) == 0 ) {
	alert("<% multilang(LANG_INVALID_PORT_NUMBER_OF_CONNECTION_REQUEST_IT_SHOULD_BE_1_65535); %>");
	document.tr069.conreqport.value = document.tr069.conreqport.defaultValue;
	document.tr069.conreqport.focus();
	return false;
  }
  if ( !checkDigitRange(document.tr069.conreqport.value,1,1,65535) ) {
  	   	alert("<% multilang(LANG_INVALID_PORT_NUMBER_OF_CONNECTION_REQUEST_IT_SHOULD_BE_1_65535); %>");
	document.tr069.conreqport.value = document.tr069.conreqport.defaultValue;
	document.tr069.conreqport.focus();
	return false;
  }

  obj.isclick = 1;
  postTableEncrypt(document.tr069.postSecurityFlag, document.tr069);
  return true;
}

function addClick(obj)
{
	if (!checkNetIP(document.tr069_acl.aclIP, 1))
		return false;
	if (!checkNetmask(document.tr069_acl.aclMask, 1))
		return false;

	obj.isclick = 1;
	postTableEncrypt(document.tr069_acl.postSecurityFlag, document.tr069_acl);
	return true;
}

function deleteClick(obj)
{
	if ( !confirm('<% multilang(LANG_CONFIRM_DELETE_ONE_ENTRY); %>') ) {
		return false;
	}
	else{
		obj.isclick = 1;
		postTableEncrypt(document.tr069_acl.postSecurityFlag, document.tr069_acl);
		return true;
	}
}

function on_submit(obj)
{
	obj.isclick = 1;
	postTableEncrypt(document.tr069_acl.postSecurityFlag, document.tr069_acl);
	return true;
}

function on_init()
{
	document.tr069.username.value =decode64(acsUsername);
	document.tr069.password.value =decode64(acsPassword);
}

</SCRIPT>
</head>

<body onLoad="on_init();">
<div class="intro_main ">
	<p class="intro_title">TR-069 <% multilang(LANG_CONFIGURATION); %></p>
	<p class="intro_content">  <% multilang(LANG_THIS_PAGE_IS_USED_TO_CONFIGURE_THE_TR_069_CPE_HERE_YOU_MAY_CHANGE_THE_SETTING_FOR_THE_ACS_S_PARAMETERS); %></p>
</div>

<div class="column clearfix">
	<div class="column_title">
		<div class="column_title_left"></div>
		<p><% multilang(LANG_ACS); %></p>
		<div class="column_title_right"></div>
	</div>
</div>
<form  name="tr069">
<div class="data_common">
<table>

	<tr>
			<th width="30%"><% multilang(LANG_URL); %>:</th>
		<td width="70%"><input type="text" name="url" size="32" maxlength="256" disabled value=<% getInfo("acs-url"); %>></td>
	</tr>
	<tr>
		<th width="30%"><% multilang(LANG_USER); %><% multilang(LANG_NAME); %>:</th>
		<td width="70%"><input type="text" name="username" size="32" maxlength="256" disabled value=""></td>
	</tr>
	<tr>
		<th width="30%"><% multilang(LANG_PASSWORD); %>:</th>
		<td width="70%"><input type="text" name="password" size="32" maxlength="256" disabled value=""></td>
	</tr>
	<tr>
		<th width="30%"><% multilang(LANG_PERIODIC_INFORM); %>:</th>
		<td width="70%">
		<input type="radio" name=enable value=0 disabled <% checkWrite("tr069-inform-0"); %> onClick="return periodicSel()"><% multilang(LANG_DISABLED); %>&nbsp;&nbsp;
		<input type="radio" name=enable value=1 disabled <% checkWrite("tr069-inform-1"); %> onClick="return periodicSel()"><% multilang(LANG_ENABLED); %>
		</td>
	</tr>
	<tr>
		<th width="30%"><% multilang(LANG_PERIODIC_INFORM_INTERVAL); %>:</th>
		<td width="70%"><input type="text" name="interval" size="32" maxlength="10" disabled value=<% getInfo("inform-interval"); %>  <% checkWrite("tr069-interval"); %> ></td>
	</tr>
</table>
</div>
<div class="column clearfix">
	<div class="column_title">
		<div class="column_title_left"></div>
		<p><% multilang(LANG_CONNECTION_REQUEST); %></p>
		<div class="column_title_right"></div>
	</div>
</div>
<div class="data_common">
<table>

	<% TR069ConPageShow("ShowAuthSelect"); %>
  <tr>
      <th width="30%"><% multilang(LANG_USER); %><% multilang(LANG_NAME); %>:</th>
      <td width="70%"><input type="text" name="conreqname" size="32" maxlength="256" disabled value=<% getInfo("conreq-name"); %> <% TR069ConPageShow("DisConReqName"); %> ></td>
  </tr>
  <tr>
      <th width="30%"><% multilang(LANG_PASSWORD); %>:</th>
      <td width="70%"><input type="text" name="conreqpw" size="32" maxlength="256" disabled value=<% getInfo("conreq-pw"); %> <% TR069ConPageShow("DisConReqPwd"); %> ></td>
  </tr>
  <tr>
      <th width="30%"><% multilang(LANG_PATH); %>:</th>
      <td width="70%"><input type="text" name="conreqpath" size="32" maxlength="31" disabled value=<% getInfo("conreq-path"); %>></td>
  </tr>
  <tr>
      <th width="30%"><% multilang(LANG_PORT); %>:</th>
      <td width="70%"><input type="text" name="conreqport" size="32" maxlength="5" disabled value=<% getInfo("conreq-port"); %>></td>
  </tr>
</table>
</div>
</form>
<br><br>
</body>
</html>
