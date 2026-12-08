<?php

namespace Rector\Tests\DowngradePhp86\Rector\CallLike\DowngradePartialFunctionApplicationRector\Fixture;

$result = array_map(str_replace('a', 'b', ?), ['abc']);

?>
-----
<?php

namespace Rector\Tests\DowngradePhp86\Rector\CallLike\DowngradePartialFunctionApplicationRector\Fixture;

$result = array_map(fn($subject) => str_replace('a', 'b', $subject), ['abc']);

?>
