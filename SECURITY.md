# Security policy

## Credentials

Never commit NVIDIA, Microsoft, or other account credentials, access tokens, refresh tokens, signing certificates, private keys, or Tizen security-profile exports.

## GFN integration

Only implement documented, authorized NVIDIA interfaces. Do not scrape private endpoints, replay captured session traffic, or ship undocumented authentication/signaling behavior. Report suspected credential exposure immediately and revoke affected credentials.

## Reporting

Open a private security advisory in the GitHub repository for vulnerabilities that could expose account data, tokens, local network services, or remote-control access.
