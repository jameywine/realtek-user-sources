<%SendWebHeadStr(); %>
<title>PON Statistics</title>
<script>
function resetClick() {
	with ( document.forms[0] ) {
		reset.value = 1;
		postTableEncrypt(document.forms[0].postSecurityFlag, document.forms[0]);
		submit();
	}
}
</script>
</head>

<body>
<div class="intro_main ">
	<p class="intro_title"><% multilang(LANG_PON_STATISTICS); %></p>
</div>

<div class="data_common data_common_notitle">
	<table>
		<tr>
			<th><% multilang(LANG_BYTES_SENT); %>:</th>
			<td><% ponGetStatus("bytes-sent"); %></td>
		</tr>
		<tr>
			<th><% multilang(LANG_BYTES_RECEIVED); %>:</th>
			<td><% ponGetStatus("bytes-received"); %></td>
		</tr>	
		<tr>
			<th><% multilang(LANG_PACKETS_SENT); %>:</th>
			<td><% ponGetStatus("packets-sent"); %></td>
		</tr>
		<tr>
			<th><% multilang(LANG_PACKETS_RECEIVED); %>:</th>
			<td><% ponGetStatus("packets-received"); %></td>
		</tr>	
		<tr>
			<th><% multilang(LANG_UNICAST_PACKETS_SENT); %>:</th>
			<td><% ponGetStatus("unicast-packets-sent"); %></td>
		</tr>
		<tr>
			<th><% multilang(LANG_UNICAST_PACKETS_RECEIVED); %>:</th>
			<td><% ponGetStatus("unicast-packets-received"); %></td>
		</tr>	
		<tr>
			<th><% multilang(LANG_MULTICAST_PACKETS_SENT); %>:</th>
			<td><% ponGetStatus("multicast-packets-sent"); %></td>
		</tr>
		<tr>
			<th><% multilang(LANG_MULTICAST_PACKETS_RECEIVED); %>:</th>
			<td><% ponGetStatus("multicast-packets-received"); %></td>
		</tr>	
		<tr>
			<th><% multilang(LANG_BROADCAST_PACKETS_SENT); %>:</th>
			<td><% ponGetStatus("broadcast-packets-sent"); %></td>
		</tr>
		<tr>
			<th><% multilang(LANG_BROADCAST_PACKETS_RECEIVED); %>:</th>
			<td><% ponGetStatus("broadcast-packets-received"); %></td>
		</tr>	
		<tr>
			<th><% multilang(LANG_FEC_ERRORS); %>:</th>
			<td><% ponGetStatus("fec-errors"); %></td>
		</tr>
		<tr>
			<th><% multilang(LANG_HEC_ERRORS); %>:</th>
			<td><% ponGetStatus("hec-errors"); %></td>
		</tr>	
		<tr>
			<th><% multilang(LANG_PACKETS_DROPPED); %>:</th>
			<td><% ponGetStatus("packets-dropped"); %></td>
		</tr>
		<tr>
			<th><% multilang(LANG_PAUSE_PACKETS_SENT); %>:</th>
			<td><% ponGetStatus("pause-packets-sent"); %></td>
		</tr>	
		<tr>
			<th><% multilang(LANG_PAUSE_PACKETS_RECEIVED); %>:</th>
			<td><% ponGetStatus("pause-packets-received"); %></td>
		</tr>
	</table>
</div>
<form action=/boaform/formPonStats method=POST name="formPonStats">
	<div class="btn_ctl">
		<input type="hidden" value="/pon-stats.asp" name="submit-url">
		<input type="hidden" value="0" name="reset">
		<input type="button" onClick="resetClick(this)" value="<% multilang(LANG_RESET_STATISTICS); %>" class="link_bg">
		<input type="hidden" name="postSecurityFlag" value="">
	</div> 
</form>
<br><br>
</body>
</html>
