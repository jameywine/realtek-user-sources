<% SendWebHeadStr();%>
<title>Ping <% multilang(LANG_DIAGNOSTICS); %></title>

<SCRIPT>
function check_web_input()
{
	if (document.ping.pingAddr.value.length ==0) {
		alert("Host Address cannot be empty.");
		document.ping.pingAddr.focus();
		return false;
	}
	var str = document.ping.pingAddr.value;
	if((str.indexOf(";") != -1) || (str.indexOf("&") != -1) || (str.indexOf("|") != -1) || (str.indexOf(" ") != -1) ){
		alert("Invalid host name.");
		document.ping.pingAddr.focus();
		return false;
	}
	if (document.ping.blocksize.value.length !=0) {
		if ( checkDigit(document.ping.blocksize.value) == 0) {
			alert("Invalid Data bloc size! It should be the decimal number (0-9)");
			document.ping.blocksize.focus();
			return false;
		}
	}

	var DataSize = parseInt(document.ping.blocksize.value, 10);
	if ( DataSize < 20 || DataSize > 5000 ) {
		alert("Data bloc size must be no less than 20 and no greater than 5000.");
		document.ping.blocksize.focus();
		return false;
	}
	if (document.ping.numberofrep.value.length !=0) {
		if ( checkDigit(document.ping.numberofrep.value) == 0) {
			alert("Invalid Number of repetition! It should be the decimal number (0-9)");
			document.ping.numberofrep.focus();
			return false;
		}
	}
	
	var NumOfRep = parseInt(document.ping.numberofrep.value, 10);
	if ( NumOfRep < 1 || NumOfRep > 1000 ) {
		alert("Number of repetition must be no less than 1 and no greater than 1000.");
		document.ping.numberofrep.focus();
		return false;
	}
}
function goClick()
{
	if (check_web_input()==false) {
		return false;
	}

	postTableEncrypt(document.ping.postSecurityFlag, document.ping);
	return true;
}
</SCRIPT>
</head>

<body>
<div class="intro_main ">
	<p class="intro_title">Ping <% multilang(LANG_DIAGNOSTICS); %></p>
	<p class="intro_content">  <% multilang(LANG_PAGE_DESC_ICMP_DIAGNOSTIC); %></p>
</div>

<form action=/boaform/formPing method=POST name="ping">
<div class="data_common data_common_notitle">
	<table>
	  <tr>
	      <th width="30%"><% multilang(LANG_HOST_ADDRESS); %>: </th>
	      <td width="70%"><input type="text" name="pingAddr" size="30" maxlength="30"></td>
	  </tr>
	  <tr>
	      <th width="30%"><% multilang(LANG_DATA_BLOCK_SIZE); %>: </th>
	      <td width="70%"><input type="text" name="blocksize" value="56" size="30" maxlength="30"></td>
	  </tr>
	  <tr>
	      <th width="30%"><% multilang(LANG_NUMBER_OF_REPETITION); %>: </th>
	      <td width="70%"><input type="text" name="numberofrep" value="5" size="30" maxlength="30"></td>
	  </tr>
	  <tr>
	  	  <th width="30%"><% multilang(LANG_WAN_INTERFACE); %>: </th>
	  	  <td width="70%"><select name="wanif"><% if_wan_list("rt-any-vpn"); %></select></td>
	  </tr>
	</table>
</div>
<div class="btn_ctl">
      <input class="link_bg" type="submit" value=" <% multilang(LANG_GO); %>" onClick="return goClick()">
      <input type="hidden" value="/ping.asp" name="submit-url">
      <input type="hidden" name="postSecurityFlag" value="">
</div>
</form>
<br><br>
</body>
</html>
