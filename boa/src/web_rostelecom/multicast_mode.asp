<% SendWebHeadStr();%>
<title><% multilang(LANG_MULTICAST_MODE); %></title>

<script>
var mode = <% fmgpon_checkWrite("omci_mc_mode"); %>;


function on_init()
{
	with (document.forms[0])
	{
		omci_mc_mode[mode].checked = true;
	}
	
}

function applyclick(obj)
{
	if ( !confirm('<% multilang(LANG_OMCI_MC_MODE_REBOOT_MSG); %>') ) {
		return false;
  	}
	else{
		obj.isclick = 1;
		postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
		return true;
	}
}
</script>
</head>

<body onLoad="on_init();">
<div class="intro_main ">
	<p class="intro_title"><% multilang(LANG_MULTICAST_MODE); %></p>
</div>
<form action=/boaform/admin/formOmciMcMode method=POST>
<div class="data_common data_common_notitle">
	<table>
		<tr>
			<th width="40%"><% multilang(LANG_MULTICAST_MODE); %>:</th>
			<td>
				<input type="radio" value="0" name="omci_mc_mode" ><% multilang(LANG_FOLLOW_OLT_CONFIGURATION); %><br>
				<input type="radio" value="1" name="omci_mc_mode" ><% multilang(LANG_ALWAYS_UNTAGGED); %>
			</td>
		</tr>
	</table>
</div>
<div class="btn_ctl clearfix">
      <input class="link_bg" type="submit" value="<% multilang(LANG_APPLY_CHANGES); %>" name="apply" onClick="return applyclick(this)">&nbsp;&nbsp;
      <input type="hidden" value="/multicast_mode.asp" name="submit-url">
      <input type="hidden" name="postSecurityFlag" value="">
</div>
</form>
<br><br>
</body>
</html>

