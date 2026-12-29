# cdstudio

Zephyr module with the hardware definitions of the cdstudio PCBs.

| Name | Type | Host board | Description |
|---|---|---|---|
| `aquanode` | Shield | Seeed XIAO | Four-channel 12 V irrigation carrier with a TLA2528 ADC |

CI builds it with Zephyr v4.5.0 for the XIAO ESP32-C6.

## Use it in a project

Add the module to the project's `west.yml`, pinned to a commit:

```yaml
manifest:
  remotes:
    - name: cdstudio
      url-base: https://github.com/ccinterod02

  projects:
    - name: cdstudio
      remote: cdstudio
      revision: <commit>
      path: modules/cdstudio
```

Then run `west update` and build with the shield:

```bash
west build -b xiao_esp32c6/esp32c6/hpcore --shield aquanode app
```

The shield describes each channel under the `aquanode_channels` node. See
[`tests/aquanode`](tests/aquanode/src/main.c) for how to read it from firmware.

## Contributing

Work goes on a branch from `develop` and reaches it through a pull request.
By convention, `main` only receives pull requests from `develop`. Both need the `build` check,
which compiles `tests/aquanode` in the workspace defined by `ci/west.yml`.
