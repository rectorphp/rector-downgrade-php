<?php

namespace Rector\Tests\DowngradePhp80\Rector\Expression\DowngradeMatchToSwitchRector\Fixture;

class KeepArmComments
{
    public function run($statusCode)
    {
        $message = match ($statusCode) {
            // success
            200, 300 => null,
            // client error
            400 => 'not found',
            // fallback
            default => 'unknown status code',
        };
    }
}

?>
-----
<?php

namespace Rector\Tests\DowngradePhp80\Rector\Expression\DowngradeMatchToSwitchRector\Fixture;

class KeepArmComments
{
    public function run($statusCode)
    {
        switch ($statusCode) {
            // success
            case 200:
            case 300:
                $message = null;
                break;
            // client error
            case 400:
                $message = 'not found';
                break;
            // fallback
            default:
                $message = 'unknown status code';
                break;
        }
    }
}

?>
