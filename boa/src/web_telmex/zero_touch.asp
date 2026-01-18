<% SendWebHeadStr();%>
<title>Zero Touch</title>
<script>
function on_submit()
{
	postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
	return true;
}
</script>
</head>

<body>
<body>
<div class="intro_main ">
	<p class="intro_title">Zero Touch</p>
	<p class="intro_content">This page is used to restore default setting.</p>
</div>

<form action=/boaform/admin/formZeroTouch method=POST name="zero_touch">
	<div class="data_common data_common_notitle">
		<table>
			<tr>
				<th width="70%">retrive pppoe setting</th>
				<td width="30%"><input type="checkbox" name="retrive" value="retrive" checked></td>
			</tr>
		</table>
	</div>
	<div class="btn_ctl">
		<input type="hidden" value="/zero_touch.asp" name="submit-url">
		<input class="link_bg" type="submit" value="Apply" onClick="return on_submit()">&nbsp;&nbsp;
		<input type="hidden" name="postSecurityFlag" value="">
	</div> 
</form>
<br><br>
</body>
</html>

