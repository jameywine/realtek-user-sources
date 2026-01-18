<% SendWebHeadStr();%>
<title><% multilang(LANG_DHCP); %> <% multilang(LANG_HELP); %></title>
</head>
<body>
<div class="intro_main ">
	<p class="intro_title"><% multilang(LANG_DHCP); %> <% multilang(LANG_HELP); %></p>
	<p class="intro_content"><br></p>
</div>
<div class="column">
	<div class="data_common">
		<table>
			<tr>
				<th width=20%><b>IP Pool Range</b></th>
				<td width=60%>available IP address range for all clients.</td>
			</tr>
			<tr>
				<th width=20%><b>Lease Time</b></th>
				<td width=60%>valid lease time.</td>
			</tr>
			<tr>
				<th width=20%><b>Gateway Address</b></th>
				<td width=60%>gateway for dhcp client.</td>
			</tr>
			<tr>
				<th width=20%><b>DNS option</b></th>
				<td width=60%>If 'Use DNS Proxy' is selected, then DUT will work as DNS proxy for any clients; else you should assign static DNS server for client.</td>
			</tr>
		</table>
	</div>
</div>
</body>
</html>

